#!/usr/bin/env python3
"""Check the invariants that the public cases do not cover.

`check.sh` runs these checks after the public cases. Each one exercises a claim
that the public cases cannot state on their own:

1. The lost-update paper trace follows the model and ends at x=1.
2. The mutex paper trace follows the model and ends at x=2.
3. Four workers with 100,000 increments each report a total of 400000.
4. An acyclic lock order, one with no cycle, over 64 locks and 64 edges
   reports no cycle.
5. A cyclic lock order over 64 locks and 64 edges reports a cycle.

Each program run stops after 30 seconds. A module that hangs fails its check,
and the checks after it still run.
"""

from pathlib import Path
import subprocess
import sys
import tempfile

from trace_model import run_trace


INVARIANT_TIMEOUT_SECONDS = 30
# The largest lock count that the interface accepts. It is also the edge limit.
LOCKS = 64


def run_bounded(command: list[str]) -> tuple:
    """Run one program check. Return its result, or why it has none."""
    try:
        # A byte that is not UTF-8 is replaced, so the check can still fail.
        result = subprocess.run(command, capture_output=True, encoding="utf-8",
                                errors="replace", check=False,
                                timeout=INVARIANT_TIMEOUT_SECONDS)
    except subprocess.TimeoutExpired:
        return None, f"timed out after {INVARIANT_TIMEOUT_SECONDS} seconds"
    except OSError as error:
        return None, f"could not run: {error}"
    return result, ""


def lock_orders() -> tuple:
    """Return an acyclic and a cyclic lock order of 64 edges each.

    Both start with one chain through every lock. The acyclic order adds a
    shortcut from the first lock to the last, so a second path reaches a lock.
    The cyclic order ends with an edge that points back to an earlier lock.
    """
    chain = [(lock, lock + 1) for lock in range(LOCKS - 1)]
    return (chain + [(0, LOCKS - 1)],
            chain + [(LOCKS - 1, LOCKS // 2)])


def run_lock_order(root: Path, name: str, edges: list) -> tuple:
    """Write one lock order as a case, and run the program on it."""
    numbers = " ".join(f"{before} {after}" for before, after in edges)
    with tempfile.TemporaryDirectory() as temporary:
        case = Path(temporary) / name
        case.write_text(f"deadlock {LOCKS} {len(edges)} {numbers}\n",
                        encoding="utf-8")
        return run_bounded([str(root / "run"), str(case)])


def main() -> int:
    root = Path(sys.argv[1]).resolve()
    checks = 0
    failures = []
    trace = Path(__file__).resolve().parent / "traces" / "counter-lost-update.trace"
    status, result = run_trace(trace)
    checks += 1
    if status != 0 or result != "final x=1 T0.r=1 T1.r=1":
        failures.append(f"paper trace did not match model: {result}")
    locked = Path(__file__).resolve().parent / "traces" / "counter-locked.trace"
    status, result = run_trace(locked)
    checks += 1
    if status != 0 or result != "final x=2 T0.r=1 T1.r=2":
        failures.append(f"mutex trace did not match model: {result}")
    expected_total = "counter total=400000\n"
    stress, problem = run_bounded([str(root / "run"), "counter", "4", "100000"])
    checks += 1
    if problem:
        failures.append(f"counter stress run {problem}")
    elif stress.returncode != 0 or stress.stdout != expected_total:
        failures.append("counter stress run did not report 400000")
    acyclic, cyclic = lock_orders()
    safe_output, problem = run_lock_order(root, "long-safe.case", acyclic)
    checks += 1
    if problem:
        failures.append(f"acyclic lock order {problem}")
    elif safe_output.returncode != 0 or safe_output.stdout != "lock-order cycle=no\n":
        failures.append("acyclic lock order was rejected")
    cycle_output, problem = run_lock_order(root, "long-cycle.case", cyclic)
    checks += 1
    if problem:
        failures.append(f"cyclic lock order {problem}")
    elif cycle_output.returncode != 0 or cycle_output.stdout != "lock-order cycle=yes\n":
        failures.append("cyclic lock order was missed")
    for failure in failures:
        print(f"FAIL {failure}")
    print(f"{checks - len(failures)}/{checks} invariant checks passed")
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
