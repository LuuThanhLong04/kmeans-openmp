"""Bien dich parallel_lab va bo test bang g++ -fopenmp, sau do chay test.

Cach dung:
    py -3 scripts/build.py              # build toi uu -O3 va chay test
    py -3 scripts/build.py --native     # them -march=native
    py -3 scripts/build.py --opt O2 --out build-O2
    python3 scripts/build.py --sanitize address,undefined --out build-asan   (chi Linux/WSL)
"""
import argparse
import json
import os
import shutil
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
EXE = ".exe" if os.name == "nt" else ""


def run(command, **kwargs):
    command = [str(part) for part in command]
    print(">", " ".join(command), flush=True)
    subprocess.run(command, check=True, **kwargs)


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--cxx", default=os.environ.get("CXX", "g++"), help="trinh bien dich")
    parser.add_argument("--out", type=Path, default=ROOT / "build", help="thu muc dau ra")
    parser.add_argument("--opt", default="O3", choices=["O0", "O1", "O2", "O3"], help="muc toi uu")
    parser.add_argument("--native", action="store_true", help="them co -march=native")
    parser.add_argument("--sanitize", choices=["address,undefined"],
                        help="build kiem tra bo nho (chi Linux/WSL)")
    parser.add_argument("--no-test", action="store_true", help="chi build, khong chay test")
    args = parser.parse_args()

    cxx = shutil.which(args.cxx)
    if cxx is None:
        parser.error(f"khong tim thay trinh bien dich: {args.cxx}")
    cxx = str(Path(cxx).absolute())
    build_env = os.environ.copy()
    if os.name == "nt":
        # cc1plus va chuong trinh test can DLL cung bo voi trinh bien dich.
        # Tranh nap nham DLL khi PATH chua ca MinGW64 va UCRT64.
        build_env["PATH"] = str(Path(cxx).parent) + os.pathsep + build_env.get("PATH", "")

    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)

    flags = ["-std=c++17", "-Wall", "-Wextra", "-fopenmp"]
    if args.sanitize:
        flags += ["-O1", "-g", "-fno-omit-frame-pointer", f"-fsanitize={args.sanitize}"]
    else:
        flags += ["-" + args.opt, "-DNDEBUG"]
    if args.native:
        flags.append("-march=native")

    # Tu tim tep nguon: tep moi them vao src/ va tests/ duoc build tu dong.
    sources = sorted((ROOT / "src").glob("*.cpp"))
    library = [s for s in sources if s.name != "main.cpp" and not s.name.startswith("cli_")]
    program = [s for s in sources if s not in library]
    tests = sorted((ROOT / "tests").glob("*.cpp"))
    include = ["-I", ROOT / "include", "-I", ROOT / "src"]

    app = out / ("parallel_lab" + EXE)
    test_app = out / ("parallel_lab_tests" + EXE)
    run([cxx, *flags, *include, *library, *program, "-o", app], env=build_env)
    if tests:
        run([cxx, *flags, *include, "-I", ROOT / "tests", *library, *tests, "-o", test_app], env=build_env)

    compiler = subprocess.check_output([cxx, "--version"], text=True, env=build_env).splitlines()[0]
    manifest = {"compiler": compiler, "flags": flags}
    (out / "build.json").write_text(json.dumps(manifest, indent=2), encoding="utf-8")

    if tests and not args.no_test:
        run([test_app, ROOT / "data" / "sample.csv"], cwd=out, env=build_env)
    print("BUILD OK:", app)


if __name__ == "__main__":
    main()
