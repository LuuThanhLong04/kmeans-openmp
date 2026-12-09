"""Tinh thong ke tu raw.csv, ghi tong_hop.csv, kiem_chung.json va ve bieu do vao figures/.

Cach dung:
    py -3 scripts/phan_tich.py results/may_tv1
    py -3 scripts/phan_tich.py results/may_tv1_hoitu
"""
import argparse
import csv
import json
import math
import statistics
import sys
from collections import defaultdict
from pathlib import Path

KEY = ["block", "task", "mode", "n", "p", "d", "k", "init", "seed", "max_iters", "cpus", "schedule", "chunk"]
INT_FIELDS = {"n", "p", "d", "k", "seed", "max_iters", "cpus", "chunk", "threads", "iterations", "converged",
              "final_empty", "rep"}


def load(path):
    rows = []
    fields = set(KEY) | INT_FIELDS | {"compute_ms", "total_ms", "score", "prepare_ms", "io_ms", "runtime_ms", "init_ms", "assign_ms", "update_ms"}
    with path.open(newline="", encoding="utf-8-sig") as file:
        reader = csv.DictReader(file)
        missing = fields - set(reader.fieldnames or [])
        if missing:
            raise ValueError(f"Thieu cot: {', '.join(sorted(missing))}")
        seen = set()
        for number, raw in enumerate(reader, 2):
            row = {}
            try:
                if None in raw:
                    raise ValueError("thua cot")
                for name in fields:
                    value = raw[name]
                    if name in INT_FIELDS:
                        row[name] = int(value)
                    elif name in ("block", "task", "mode", "init", "schedule"):
                        if not value:
                            raise ValueError(f"{name} rong")
                        row[name] = value
                    else:
                        row[name] = float(value)
                        if not math.isfinite(row[name]):
                            raise ValueError(f"{name} khong huu han")
                        if name.endswith('_ms') and row[name] < 0:
                            raise ValueError(f"{name} am")
                if row['p'] < 1 or row['threads'] != row['p'] or row['rep'] < 1:
                    raise ValueError("so luong/rep khong hop le")
                if row['task'] not in ('a1', 'a2') or row['converged'] not in (0, 1):
                    raise ValueError("task/converged khong hop le")
                if row['mode'] not in MODE_ORDER or row['schedule'] not in SCHEDULE_ORDER:
                    raise ValueError("mode/schedule khong hop le")
                if row['n'] < 1 or any(row[k] < 0 for k in INT_FIELDS):
                    raise ValueError("tham so nguyen khong hop le")
                if row['task'] == 'a2' and not (1 <= row['iterations'] <= row['max_iters'] and row['d'] > 0 and 1 <= row['k'] <= row['n']):
                    raise ValueError("tham so A2 khong hop le")
                identity = tuple(row[k] for k in KEY) + (row['rep'],)
                if identity in seen:
                    raise ValueError("trung cau hinh va rep")
                seen.add(identity)
            except (ValueError, TypeError) as error:
                raise ValueError(f"Dong {number}: {error}") from error
            rows.append(row)
    if not rows:
        raise ValueError("raw.csv khong co mau")
    return rows


def spread(values):
    """median, Q1, Q3 (noi suy inclusive), min, max."""
    values = sorted(values)
    if len(values) == 1:
        v = values[0]
        return {"median": v, "q1": v, "q3": v, "min": v, "max": v}
    q1, med, q3 = statistics.quantiles(values, n=4, method="inclusive")
    return {"median": med, "q1": q1, "q3": q3, "min": values[0], "max": values[-1]}


def summarize(rows):
    groups = defaultdict(list)
    for row in rows:
        groups[tuple(row[k] for k in KEY)].append(row)

    stats = {}
    for key, items in groups.items():
        s = dict(zip(KEY, key))
        s["runs"] = len(items)
        compute = spread([r["compute_ms"] for r in items])
        total = spread([r["total_ms"] for r in items])
        for name, value in compute.items():
            s[f"compute_{name}"] = value
        s["compute_iqr"] = compute["q3"] - compute["q1"]
        s["total_median"] = total["median"]
        s["total_iqr"] = total["q3"] - total["q1"]
        for name in ("prepare_ms", "io_ms", "runtime_ms", "init_ms", "assign_ms", "update_ms"):
            s[f"{name}_median"] = statistics.median(r[name] for r in items)
        s["iterations_median"] = statistics.median(r["iterations"] for r in items)
        s["converged_runs"] = sum(r["converged"] for r in items)
        s["score_median"] = statistics.median(r["score"] for r in items)
        s["per_iter_ms"] = (s["compute_median"] / s["iterations_median"]) if s["iterations_median"] else ""
        stats[key] = s

    # Speedup so voi ban tuan tu cung khoi, cung tham so (mode serial, p = 1, lich static).
    fixed = {"mode": "serial", "p": 1, "schedule": "static", "chunk": 0}
    for key, s in stats.items():
        for name in ('speedup_compute', 'speedup_total', 'efficiency_compute', 'karp_flatt', 'score_diff_vs_serial', 'same_as_serial'):
            s[name] = ''
        s['baseline_status'] = 'ok'
        s['validation_reason'] = ''
        base_key = tuple(fixed.get(k, s[k]) for k in KEY)
        base = stats.get(base_key)
        if base is None:
            s['baseline_status'] = 'missing'
            s['validation_reason'] = 'Thieu serial cung khoi va tham so'
            continue
        p = s["p"]
        for metric in ('compute', 'total'):
            if base[f'{metric}_median'] > 0 and s[f'{metric}_median'] > 0:
                ratio = base[f'{metric}_median'] / s[f'{metric}_median']
                if math.isfinite(ratio) and ratio > 0:
                    s[f'speedup_{metric}'] = ratio
            if s[f'speedup_{metric}'] == '':
                s['validation_reason'] += f'{metric}: thoi gian/ti so khong hop le; '
        if s['speedup_compute'] != '':
            s["efficiency_compute"] = s["speedup_compute"] / p
        if p > 1 and s['speedup_compute'] != '':
            # Karp-Flatt: phan tuan tu uoc luong tu thuc nghiem
            s["karp_flatt"] = (1 / s["speedup_compute"] - 1 / p) / (1 - 1 / p)
        if s["task"] == "a2":
            s["score_diff_vs_serial"] = abs(s["score_median"] - base["score_median"])
            # Compare every run, so a median cannot hide an incorrect repeat.
            baseline_runs = groups[base_key]
            reference = baseline_runs[0]
            def matches(r):
                return (abs(r['score'] - reference['score']) <= 1e-6 * max(1.0, abs(reference['score']))
                        and r['iterations'] == reference['iterations']
                        and r['converged'] == reference['converged'])
            if not all(matches(r) for r in baseline_runs):
                s['validation_reason'] += 'Baseline khong nhat quan; '
            else:
                s['same_as_serial'] = int(all(matches(r) for r in groups[key]))
    for s in stats.values():
        for name, value in s.items():
            if isinstance(value, float) and not math.isfinite(value):
                raise ValueError(f'Tran so khi tinh {name}; khong ghi NaN/Infinity vao CSV')
    return list(stats.values())


BLOCK_ORDER = ["a1_scale", "a2_scale", "a2_sync", "a2_sched", "a2_dim", "a2_k", "a2_init", "a2_cpu", "conv"]
MODE_ORDER = ["serial", "omp", "local", "atomic", "reduction", "critical"]
SCHEDULE_ORDER = ["static", "dynamic", "guided"]


def sort_key(s):
    block = BLOCK_ORDER.index(s["block"]) if s["block"] in BLOCK_ORDER else 99
    return (block, s["n"], s["d"], s["k"], s["init"], s["seed"], s["max_iters"], s["cpus"],
            MODE_ORDER.index(s["mode"]), s["p"], SCHEDULE_ORDER.index(s["schedule"]), s["chunk"])


def write_summary(summary, out):
    columns = []
    for s in summary:
        for name in s:
            if name not in columns:
                columns.append(name)
    with (out / "tong_hop.csv").open("w", newline="", encoding="utf-8-sig") as file:
        writer = csv.DictWriter(file, fieldnames=columns, restval="")
        writer.writeheader()
        for s in sorted(summary, key=sort_key):
            writer.writerow(s)


def pick(summary, **match):
    return [s for s in summary if all(s[k] == v for k, v in match.items())]


def plot_scaling(plt, summary, block, title, path):
    rows = pick(summary, block=block)
    if not rows:
        return
    parallel_mode = "omp" if rows[0]["task"] == "a1" else "local"
    sizes = sorted({s["n"] for s in rows})
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(10, 4))
    max_p = 1
    for n in sizes:
        line = sorted([s for s in pick(rows, n=n, mode=parallel_mode) if s['speedup_compute'] != ''], key=lambda s: s["p"])
        if not line:
            continue
        ps = [s["p"] for s in line]
        max_p = max(max_p, *ps)
        ax1.plot(ps, [s["speedup_compute"] for s in line], marker="o", label=f"N = {n:,}")
        ax2.plot(ps, [100 * s["efficiency_compute"] for s in line], marker="o", label=f"N = {n:,}")
    ax1.plot([1, max_p], [1, max_p], "k--", linewidth=1, label="Lý tưởng")
    ticks = sorted({s["p"] for s in rows})
    ax1.set_xticks(ticks)
    ax2.set_xticks(ticks)
    ax1.set(xlabel="Số luồng", ylabel="Speedup (phần tính toán)", title="Speedup")
    ax2.set(xlabel="Số luồng", ylabel="Efficiency (%)", title="Efficiency")
    for ax in (ax1, ax2):
        ax.grid(alpha=0.3)
        ax.legend()
    fig.suptitle(title)
    fig.tight_layout()
    fig.savefig(path, dpi=150)
    plt.close(fig)


def plot_sync(plt, summary, path):
    rows = pick(summary, block="a2_sync")
    if not rows:
        return
    serial = pick(rows, mode="serial")
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(10, 4))
    for mode in ("local", "atomic", "reduction", "critical"):
        line = sorted(pick(rows, mode=mode), key=lambda s: s["p"])
        if not line:
            continue
        ps = [s["p"] for s in line]
        med = [s["compute_median"] for s in line]
        low = [s["compute_median"] - s["compute_q1"] for s in line]
        high = [s["compute_q3"] - s["compute_median"] for s in line]
        ax1.errorbar(ps, med, yerr=[low, high], marker="o", capsize=3, label=mode)
    if serial:
        ax1.axhline(serial[0]["compute_median"], color="k", linestyle="--", linewidth=1, label="tuần tự")
    ax1.set_xticks(sorted({s["p"] for s in rows}))
    ax1.set(xlabel="Số luồng", ylabel="Thời gian tính (ms), median và Q1–Q3", title="So sánh cách cộng dồn")
    ax1.grid(alpha=0.3)
    ax1.legend()
    top = max(s["p"] for s in rows)
    modes = ["serial", "local", "atomic", "reduction", "critical"]
    bars = [pick(rows, mode=m, p=(1 if m == "serial" else top)) for m in modes]
    names = [m for m, b in zip(modes, bars) if b]
    assign = [b[0]["assign_ms_median"] for b in bars if b]
    update = [b[0]["update_ms_median"] for b in bars if b]
    ax2.bar(names, assign, label="bước gán")
    ax2.bar(names, update, bottom=assign, label="bước cập nhật")
    ax2.set(ylabel="ms (median)", title=f"Tách hai bước (song song: {top} luồng)")
    ax2.legend()
    fig.tight_layout()
    fig.savefig(path, dpi=150)
    plt.close(fig)


def plot_sched(plt, summary, path):
    rows = pick(summary, block="a2_sched")
    serial = pick(rows, mode="serial")
    rows = [s for s in rows if s["mode"] != "serial"]
    if not rows:
        return
    ps = sorted({s["p"] for s in rows})
    labels = []
    for s in sorted(rows, key=lambda s: (SCHEDULE_ORDER.index(s["schedule"]), s["chunk"])):
        name = s["schedule"] + ("" if s["chunk"] == 0 else f",{s['chunk']}")
        if name not in labels:
            labels.append(name)
    fig, ax = plt.subplots(figsize=(8, 4))
    width = 0.8 / len(ps)
    for j, p in enumerate(ps):
        values = []
        for name in labels:
            schedule, _, chunk = name.partition(",")
            hit = pick(rows, p=p, schedule=schedule, chunk=int(chunk or 0))
            values.append(hit[0]["compute_median"] if hit else None)
        positions = [i for i, v in enumerate(values) if v is not None]
        ax.bar([i + (j - (len(ps) - 1) / 2) * width for i in positions], [values[i] for i in positions], width=width,
               label=f"{p} luồng")
    if serial:
        ax.axhline(serial[0]["compute_median"], color="k", linestyle="--", linewidth=1, label="tuần tự")
    ax.set_xticks(range(len(labels)))
    ax.set_xticklabels(labels)
    ax.set(xlabel="Lịch chia (schedule, chunk)", ylabel="Thời gian tính (ms, median)",
           title="Ảnh hưởng của lịch chia vòng lặp bước gán (local)")
    ax.legend()
    ax.grid(alpha=0.3, axis="y")
    fig.tight_layout()
    fig.savefig(path, dpi=150)
    plt.close(fig)


def plot_init(plt, summary, path):
    rows = pick(summary, block="a2_init", mode="serial")
    if not rows:
        return
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(10, 4))
    for init, label in (("random", "Random"), ("kpp", "K-means++")):
        line = sorted(pick(rows, init=init), key=lambda s: s["seed"])
        seeds = [s["seed"] for s in line]
        ax1.plot(seeds, [s["score_median"] for s in line], marker="o", label=label)
        ax2.plot(seeds, [s["iterations_median"] for s in line], marker="o", label=label)
    ax1.set(xlabel="Seed khởi tạo", ylabel="SSE cuối", title="Chất lượng phân cụm")
    ax1.set_xticks(seeds)
    ax2.set_xticks(seeds)
    ax2.set(xlabel="Seed khởi tạo", ylabel="Số vòng Lloyd", title="Tốc độ hội tụ")
    for ax in (ax1, ax2):
        ax.grid(alpha=0.3)
        ax.legend()
    fig.tight_layout()
    fig.savefig(path, dpi=150)
    plt.close(fig)


def plot_convergence(plt, summary, folder, path):
    rows = pick(summary, block="conv")
    if not rows:
        return
    capped = [s for s in rows if s["max_iters"] == 80 and s["converged_runs"] == 0]
    if any(not pick(rows, d=s['d'], init=s['init'], seed=s['seed'], max_iters=400)
           for s in pick(rows, max_iters=80)):
        raise ValueError('Thieu cap doi chieu 80/400')
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11, 4))
    labels, at80, at400 = [], [], []
    for s in sorted(pick(rows, max_iters=80), key=lambda s: (s["d"], s["init"], s["seed"])):
        twin = pick(rows, d=s["d"], init=s["init"], seed=s["seed"], max_iters=400)
        if not twin:
            continue
        labels.append(f"D{s['d']}-{'R' if s['init'] == 'random' else 'K'}{s['seed']}")
        at80.append(s["iterations_median"])
        at400.append(twin[0]["iterations_median"] if twin else 0)
    x = range(len(labels))
    ax1.bar([i - 0.2 for i in x], at80, width=0.4, label="trần 80")
    ax1.bar([i + 0.2 for i in x], at400, width=0.4, label="trần 400")
    ax1.axhline(80, color="k", linestyle="--", linewidth=1)
    ax1.set_xticks(list(x))
    ax1.set_xticklabels(labels, rotation=90, fontsize=7)
    ax1.set(ylabel="Số vòng", title="Số vòng đến khi dừng (R = Random, K = K-means++)")
    ax1.legend()
    selected = (capped or pick(rows, max_iters=80))[:6]
    for s in selected:
        trace = folder / "traces" / f"d{s['d']}_{s['init']}_s{s['seed']}_cap400.csv"
        if not trace.is_file():
            raise ValueError(f'Thieu trace: {trace}')
        with trace.open(encoding="utf-8") as file:
            data = list(csv.DictReader(file))
        shifts = [float(r["max_center_shift"]) for r in data]
        if not data or any(not math.isfinite(v) or v < 0 for v in shifts):
            raise ValueError(f"Trace khong hop le: {trace}")
        twin = pick(rows, d=s['d'], init=s['init'], seed=s['seed'], max_iters=400)[0]
        if len(data) != twin['iterations_median'] or [int(r['iteration']) for r in data] != list(range(1, len(data) + 1)):
            raise ValueError(f'Trace khong khop so vong: {trace}')
        ax2.semilogy(range(1, len(shifts) + 1), shifts, label=f"D{s['d']} {s['init']} seed {s['seed']}")
    ax2.axhline(0.001, color="k", linestyle=":", linewidth=1, label="ngưỡng 0,001")
    ax2.axvline(80, color="gray", linestyle="--", linewidth=1)
    ax2.set(xlabel="Vòng", ylabel="Độ dịch tâm lớn nhất (log; 0 không hiện)", title="Trace trần 400 (tối đa 6 ca)")
    ax2.legend(fontsize=7)
    fig.tight_layout()
    fig.savefig(path, dpi=150)
    plt.close(fig)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("folder", type=Path, help="thu muc chua raw.csv")
    args = parser.parse_args()
    folder = args.folder
    try:
        rows = load(folder / "raw.csv")
    except (OSError, ValueError) as error:
        parser.exit(1, f"Loi: {error}\n")
    try:
        summary = summarize(rows)
    except (ValueError, OverflowError) as error:
        parser.exit(1, f'Loi thong ke: {error}\n')
    write_summary(summary, folder)

    a2_parallel = [s for s in summary if s["task"] == "a2" and s["mode"] != "serial" and "same_as_serial" in s]
    validation = {
        "samples": len(rows),
        "configurations": len(summary),
        "a2_parallel_configurations": len(a2_parallel),
        "a2_mismatch_vs_serial": sum(s["same_as_serial"] == 0 for s in a2_parallel),
        "a2_unverified_configurations": sum(s['same_as_serial'] == '' for s in a2_parallel),
        "missing_baseline_configurations": sum(s['baseline_status'] == 'missing' for s in summary),
        "a2_runs_hit_iteration_cap": sum(r["converged"] == 0 and r['iterations'] == r['max_iters'] for r in rows if r["task"] == "a2"),
        "configurations_below_five_runs": sum(s['runs'] < 5 for s in summary),
        "perf_configurations_below_five_runs": sum(s['runs'] < 5 and s['block'] != 'conv' for s in summary),
        "invalid_timing_configurations": sum('thoi gian' in s['validation_reason'] for s in summary),
        "notes": ['conv duoc thiet ke 1 lan/cau hinh; khong dung de ket luan hieu nang'],
    }
    (folder / "kiem_chung.json").write_text(json.dumps(validation, indent=2), encoding="utf-8")
    print(json.dumps(validation, indent=2))

    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except ImportError:
        print("Chua cai matplotlib: bo qua bieu do (py -3 -m pip install matplotlib)")
        validation['figures'] = {'all': 'skipped: Chua cai matplotlib'}
        (folder / 'kiem_chung.json').write_text(json.dumps(validation, indent=2), encoding='utf-8')
        return 1
    figures = folder / "figures"
    figures.mkdir(exist_ok=True)
    plots = [
        ('a1_scale', 'a1_tang_toc', {'n', 'p', 'mode'}, lambda p: plot_scaling(plt, summary, 'a1_scale', 'A1', p)),
        ('a2_scale', 'a2_tang_toc', {'n', 'p', 'mode'}, lambda p: plot_scaling(plt, summary, 'a2_scale', 'A2 local', p)),
        ('a2_sync', 'a2_dong_bo', {'mode', 'p'}, lambda p: plot_sync(plt, summary, p)),
        ('a2_sched', 'a2_lich_chia', {'mode', 'p', 'schedule', 'chunk'}, lambda p: plot_sched(plt, summary, p)),
        ('a2_init', 'a2_khoi_tao', {'mode', 'p', 'seed', 'init'}, lambda p: plot_init(plt, summary, p)),
        ('conv', 'hoi_tu', {'d', 'seed', 'init', 'max_iters'}, lambda p: plot_convergence(plt, summary, folder, p)),
    ]
    validation['figures'] = {}
    for block, name, varying, plot in plots:
        path = figures / (name + '.png')
        selected = pick(summary, block=block)
        reason = ''
        if not selected:
            reason = 'Khong co du lieu khoi ' + block
        elif any(len({s[k] for s in selected}) > 1 for k in KEY if k not in varying):
            reason = 'Nhieu dieu kien co dinh: can tach bo du lieu de tranh tron cau hinh'
        elif name in ('a1_tang_toc', 'a2_tang_toc') and not any(s['mode'] != 'serial' and s['speedup_compute'] != '' for s in selected):
            reason = 'Khong co speedup song song hop le'
        elif block == 'conv' and (not {80, 400} <= {s['max_iters'] for s in selected} or not list((folder / 'traces').glob('*.csv'))):
            reason = 'Thieu cap 80/400 hoac trace'
        if reason:
            if path.exists():
                path.unlink()  # Remove only this script's obsolete generated figure.
            validation['figures'][path.name] = 'skipped: ' + reason
        else:
            try:
                if path.exists():
                    path.unlink()
                plot(path)
                validation['figures'][path.name] = 'created' if path.is_file() else 'skipped: Khong co du lieu phu hop'
            except (OSError, ValueError, KeyError) as error:
                plt.close('all')
                if path.exists():
                    path.unlink()
                validation['figures'][path.name] = 'skipped: ' + str(error)
    (folder / 'kiem_chung.json').write_text(json.dumps(validation, indent=2, ensure_ascii=False, allow_nan=False), encoding='utf-8')
    print(json.dumps(validation['figures'], indent=2, ensure_ascii=False))
    print("Da ghi tong_hop.csv, kiem_chung.json va figures/ trong", folder)
    return 0


if __name__ == "__main__":
    sys.exit(main())
