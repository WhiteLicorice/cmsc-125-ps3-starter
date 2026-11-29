#include <stdio.h>

int main(void)
{
    puts("T0 holds L0 and waits for L1");
    puts("T1 holds L1 and waits for L0");
    puts("cycle: T0 -> L1 -> T1 -> L0 -> T0");
    puts("prevention: acquire L0 before L1");
    return 0;
}
