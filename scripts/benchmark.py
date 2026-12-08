"""Chay thi nghiem va luu so lieu goc (raw.csv) cung thong tin moi truong (environment.json).

Bo "perf" (hieu nang): moi cau hinh chay 1 lan khoi dong bo di, sau do REPS lan do;
moi lan la mot tien trinh moi; thu tu cau hinh duoc xao tron o moi luot.
Bo "convergence" (chat luong hoi tu): chay ban tuan tu voi tran 80 va 400 vong,
moi cau hinh 1 lan (ket qua tat dinh) va ghi trace SSE theo vong.

Cach dung:
    py -3 scripts/benchmark.py --out results/thu --label "may TV1" --quick
    py -3 scripts/benchmark.py --out results/may_tv1 --label "may TV1" --threads 1 2 4 6 8 12
    py -3 scripts/benchmark.py --suite convergence --out results/may_tv1_hoitu --label "may TV1"
"""
import argparse
import csv
import json
import os
import platform
import random
import subprocess
import sys
from dataclasses import asdict, dataclass, replace
from datetime import datetime
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
EXE = ".exe" if os.name == "nt" else ""
COLUMNS = ["threads", "prepare_ms", "io_ms", "runtime_ms", "init_ms", "compute_ms", "total_ms",
           "score", "iterations", "converged", "final_empty", "assign_ms", "update_ms"]

try:
    import psutil  # tuy chon: so loi vat ly, RAM, gioi han CPU
except ImportError:
    psutil = None


@dataclass(frozen=True)
class Job:
    block: str          # nhom thi nghiem
    task: str           # a1 | a2
    mode: str           # serial | omp | local | atomic | reduction | critical
    n: int
    p: int = 1          # so luong
    d: int = 0
    k: int = 0
    init: str = "-"
    seed: int = 0
    max_iters: int = 80
    cpus: int = 0       # 0 = khong gioi han; > 0 = chi cho phep dung `cpus` CPU logic
    schedule: str = "static"  # lich chia buoc gan: static | dynamic | guided
    chunk: int = 0            # 0 = kich thuoc mac dinh cua lich

    def command(self, binary, trace=None):
        cmd = [str(binary), self.task, "--mode", self.mode, "--n", str(self.n), "--threads", str(self.p)]
        if self.task == "a2":
            cmd += ["--d", str(self.d), "--k", str(self.k), "--init", self.init,
                    "--seed", str(self.seed), "--max-iters", str(self.max_iters),
                    "--schedule", self.schedule, "--chunk", str(self.chunk)]
            if trace is not None:
                cmd += ["--trace-out", str(trace)]
        return cmd


def perf_jobs(threads, quick, cpu_limit):
    a1_sizes = [10_000, 100_000, 1_000_000] if quick else [100_000, 1_000_000, 10_000_000]
    a2_sizes = [2_000, 10_000, 50_000] if quick else [10_000, 100_000, 1_000_000]
    scan_n = 10_000 if quick else 100_000
    top = threads[-1]
    base = Job("a2", "a2", "serial", scan_n, d=12, k=8, init="kpp", seed=42)
    jobs = []
    # A1: 3 kich thuoc, tuan tu va OpenMP voi moi so luong
    for n in a1_sizes:
        jobs.append(Job("a1_scale", "a1", "serial", n))
        jobs += [Job("a1_scale", "a1", "omp", n, p=p) for p in threads]
    # A2: 3 kich thuoc, tuan tu va local voi moi so luong
    for n in a2_sizes:
        jobs.append(replace(base, block="a2_scale", n=n))
        jobs += [replace(base, block="a2_scale", n=n, mode="local", p=p) for p in threads]
    # A2: so sanh 4 cach xu ly tranh chap khi cong don
    jobs.append(replace(base, block="a2_sync"))
    for mode in ("local", "atomic", "reduction", "critical"):
        jobs += [replace(base, block="a2_sync", mode=mode, p=p) for p in threads]
    # A2: lich chia buoc gan (Bai 3-3: schedule; Bai 3-2: chia deu va gan dong)
    jobs.append(replace(base, block="a2_sched"))
    sched_threads = sorted({t for t in (threads[len(threads) // 2], top)})
    for schedule, chunk in (("static", 0), ("dynamic", 1), ("dynamic", 1000), ("guided", 0)):
        jobs += [replace(base, block="a2_sched", mode="local", p=p, schedule=schedule, chunk=chunk)
                 for p in sched_threads]
    # A2: so chieu D, so cum K, cach khoi tao (tuan tu va local voi so luong lon nhat)
    for d in (4, 12, 24):
        jobs += [replace(base, block="a2_dim", d=d), replace(base, block="a2_dim", d=d, mode="local", p=top)]
    for k in (4, 8, 16):
        jobs += [replace(base, block="a2_k", k=k), replace(base, block="a2_k", k=k, mode="local", p=top)]
    for seed in range(42, 47):
        for init in ("random", "kpp"):
            jobs += [replace(base, block="a2_init", seed=seed, init=init),
                     replace(base, block="a2_init", seed=seed, init=init, mode="local", p=top)]
    # A2: gioi han so CPU logic duoc dung (so "core")
    if psutil is not None:
        for c in (1, 2, 4, 6):
            if c <= cpu_limit and c <= top:
                jobs += [replace(base, block="a2_cpu", cpus=c),
                         replace(base, block="a2_cpu", cpus=c, mode="local", p=c)]
    else:
        print("Canh bao: chua cai psutil nen bo qua khoi a2_cpu (py -3 -m pip install psutil)")
    return jobs


def convergence_jobs(quick):
    n = 10_000 if quick else 100_000
    jobs = []
    for d in (4, 12):
        for seed in range(42, 47):
            for init in ("random", "kpp"):
                for cap in (80, 400):
                    jobs.append(Job("conv", "a2", "serial", n, d=d, k=8, init=init, seed=seed, max_iters=cap))
    return jobs


def machine_info():
    info = {"platform": platform.platform(), "machine": platform.machine(),
            "processor": platform.processor(), "logical_cpus": os.cpu_count(),
            "python": platform.python_version()}
    if psutil is not None:
        info["physical_cores"] = psutil.cpu_count(logical=False)
        info["ram_gib"] = round(psutil.virtual_memory().total / 2**30, 2)
    if os.name == "nt":
        query = ("Get-CimInstance Win32_Processor | Select-Object -First 1 "
                 "Name,NumberOfCores,NumberOfLogicalProcessors,MaxClockSpeed | ConvertTo-Json -Compress")
        try:
            out = subprocess.check_output(["powershell", "-NoProfile", "-Command", query],
                                          text=True, timeout=60)
            info["cpu"] = json.loads(out)
        except (OSError, subprocess.SubprocessError, ValueError) as error:
            info["cpu"] = f"khong doc duoc ({type(error).__name__})"
    elif Path("/proc/cpuinfo").is_file():
        for line in Path("/proc/cpuinfo").read_text().splitlines():
            if line.startswith("model name"):
                info["cpu"] = line.split(":", 1)[1].strip()
                break
    return info


def run_once(job, binary, env, trace=None):
    original = None
    if job.cpus and psutil is not None:
        me = psutil.Process()
        original = me.cpu_affinity()
        me.cpu_affinity(original[:job.cpus])  # tien trinh con ke thua gioi han nay
    try:
        done = subprocess.run(job.command(binary, trace), capture_output=True, text=True, env=env)
    finally:
        if original is not None:
            psutil.Process().cpu_affinity(original)
    if done.returncode != 0:
        raise RuntimeError(f"Chay loi {job}:\n{done.stderr}")
    values = done.stdout.strip().splitlines()[-1].split(",")
    if len(values) != len(COLUMNS):
        raise RuntimeError(f"Dau ra khong dung dinh dang: {done.stdout!r}")
    row = dict(zip(COLUMNS, values))
    if int(row["threads"]) != job.p:
        raise RuntimeError(f"So luong thuc te {row['threads']} khac yeu cau {job.p}: {job}")
    return row


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out", type=Path, required=True, help="thu muc ket qua (phai chua ton tai raw.csv)")
    parser.add_argument("--label", required=True, help="ten may, ghi vao environment.json")
    parser.add_argument("--suite", choices=["perf", "convergence"], default="perf")
    parser.add_argument("--threads", type=int, nargs="+", default=[1, 2, 4, 6, 8, 12])
    parser.add_argument("--reps", type=int, default=5, help="so lan do moi cau hinh (>= 5)")
    parser.add_argument("--quick", action="store_true", help="kich thuoc nho de chay thu nhanh")
    parser.add_argument("--binary", type=Path, default=ROOT / "build" / ("parallel_lab" + EXE))
    args = parser.parse_args()

    if args.suite == "perf" and args.reps < 5:
        parser.error("de bai yeu cau moi cau hinh chay it nhat 5 lan")
    binary = args.binary.resolve()
    if not binary.is_file():
        parser.error(f"khong thay {binary}; hay chay scripts/build.py truoc")
    logical = os.cpu_count() or 1
    threads = sorted({t for t in args.threads if 1 <= t <= logical} | {1})
    dropped = sorted(set(args.threads) - set(threads))
    if dropped:
        print(f"Bo qua so luong {dropped} vi may chi co {logical} CPU logic")
    out = args.out
    if (out / "raw.csv").exists():
        parser.error(f"{out} da co raw.csv; hay dung --out khac de khong ghi de so lieu cu")
    out.mkdir(parents=True, exist_ok=True)

    env = dict(os.environ)
    env["OMP_DYNAMIC"] = "false"
    env.pop("OMP_NUM_THREADS", None)

    if args.suite == "perf":
        jobs = perf_jobs(threads, args.quick, logical)
        reps = args.reps
    else:
        jobs = convergence_jobs(args.quick)
        reps = 1
        (out / "traces").mkdir(exist_ok=True)

    build_info = binary.parent / "build.json"
    environment = {
        "label": args.label,
        "recorded_local_time": datetime.now().isoformat(timespec="seconds"),
        "suite": args.suite, "quick": args.quick, "threads": threads, "reps": reps,
        "jobs": len(jobs), "machine": machine_info(),
        "build": json.loads(build_info.read_text(encoding="utf-8")) if build_info.exists() else None,
        "program_info": subprocess.check_output([str(binary), "info"], text=True).splitlines(),
        "omp_env": {k: v for k, v in env.items() if k.startswith(("OMP_", "GOMP_"))},
        "gpu_used": False,
        "data_seed": 2026, "tolerance": 0.001,
    }
    (out / "environment.json").write_text(json.dumps(environment, indent=2, ensure_ascii=False), encoding="utf-8")

    order = list(jobs)
    shuffler = random.Random(2026)
    if args.suite == "perf":
        print(f"Khoi dong: chay moi cau hinh 1 lan ({len(jobs)} cau hinh)...", flush=True)
        for job in order:
            run_once(job, binary, env)

    fields = list(asdict(jobs[0]).keys()) + ["rep"] + COLUMNS
    with (out / "raw.partial.csv").open("w", newline="", encoding="utf-8") as file:
        writer = csv.DictWriter(file, fieldnames=fields)
        writer.writeheader()
        for rep in range(1, reps + 1):
            shuffler.shuffle(order)
            for i, job in enumerate(order, 1):
                trace = None
                if args.suite == "convergence":
                    trace = out / "traces" / f"d{job.d}_{job.init}_s{job.seed}_cap{job.max_iters}.csv"
                row = run_once(job, binary, env, trace)
                writer.writerow({**asdict(job), "rep": rep, **row})
                if i % 20 == 0 or i == len(order):
                    print(f"  luot {rep}/{reps}: {i}/{len(order)} cau hinh", flush=True)
            file.flush()
    (out / "raw.partial.csv").replace(out / "raw.csv")
    print(f"Xong: {len(jobs) * reps} lan do luu tai {out / 'raw.csv'}")


if __name__ == "__main__":
    sys.exit(main())
