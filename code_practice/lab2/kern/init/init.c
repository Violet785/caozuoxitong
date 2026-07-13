#include <pmm.h>
#include <clock.h>
#include <defs.h>
#include <intr.h>
#include <stdio.h>
#include <string.h>
#include <trap.h>
int kern_init(void) __attribute__((noreturn));
extern void hmc_wrkgp(unsigned long gp);
extern void hmc_wrtimer(unsigned long delta);
extern void hmc_mtinten(void);

volatile size_t ticks;

int kern_init(void) {
    extern char edata[], end[];
    memset(edata, 0, end - edata);

    pmm_init();
    cprintf("(THU.CST) os is loading ...\n");

    register unsigned long gp __asm__("$29");
    hmc_wrkgp(gp);
    idt_init();
    hmc_mtinten();
    intr_enable();

    ticks = 0;
    hmc_wrtimer(1);
    cprintf("++ started, waiting for 100 ticks...\n");

    while (1);
}
