<!--no-pdf-->
# Deadlock Example

The program prints one deadlocked state. It reports each thread's held lock and its wait. It then traces the cycle from T0 through L1, T1, and L0 and back to T0. It ends with the lock order that prevents the cycle. The output is fixed. The program starts no threads.

## The Model

Thread T0 holds L0 and asks for L1. Thread T1 holds L1 and asks for L0. Each thread waits for a lock the other holds, so neither can release its own, and the wait never ends.

The cycle runs T0 to L1 to T1 to L0 and back to T0. This is the wait-for graph. The lock-order graph in the manual draws only L0 -> L1 and L1 -> L0, the same two-lock cycle.

If every thread takes L0 before L1, no cycle can form. The program prints the deadlocked state, the cycle, and that prevention line. Its output stays fixed.

`make check` compares the program's four output lines against the checked-in expected file. It prints `1 of 1 outputs match` when they agree.

Run commands in this directory. You need a C compiler and `make`.

Build with `make`. Compare output with `make check`. Remove generated files with `make clean`.
