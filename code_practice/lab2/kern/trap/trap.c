#include <clock.h>
#include <defs.h>
#include <stdio.h>
#include <trap.h>

#define TICK_NUM 100
extern volatile size_t ticks;

void trap(struct trapframe *tf) {
    /* re-arm 定时器 */
    register unsigned long r16 __asm__("$16") = 1;
    __asm__ __volatile__("sys_call %1" :: "r"(r16), "i"(0x3B));

    ticks++;
    if (ticks % TICK_NUM == 0) {
        cprintf("%d ticks\n", ticks);
    }
}

#define HMC_wrent 0x34
extern char entInt[], entIF[], entMM[], entArith[];

static void wrent(void *e, unsigned long n) {
    register unsigned long r0 __asm__("$0");
    register unsigned long r16 __asm__("$16") = (unsigned long)e;
    register unsigned long r17 __asm__("$17") = n;
    __asm__ __volatile__("sys_call %3" : "=r"(r16),"=r"(r17),"=r"(r0) : "i"(HMC_wrent),"0"(r16),"1"(r17) : "$1","$22","$23","$24","$25");
}

void idt_init(void) {
    wrent(entInt, 0); wrent(entArith, 1); wrent(entMM, 2); wrent(entIF, 3);
    cprintf("++ trap entries registered\n");
}
void print_trapframe(struct trapframe *tf) {}
void print_regs(struct pushregs *gpr) {}
