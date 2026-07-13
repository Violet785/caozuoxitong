#include <intr.h>
#include <stdio.h>

extern unsigned long hmc_rdps(void);
extern unsigned long hmc_swpipl(unsigned long ipl);

void intr_enable(void) {
    cprintf("++ PS before: 0x%016lx\n", hmc_rdps());
    hmc_swpipl(0);
    cprintf("++ PS after: 0x%016lx\n", hmc_rdps());
}

void intr_disable(void) {
    hmc_swpipl(7);
}
int intr_get(void) {
    unsigned long ps = hmc_rdps();
    return (ps & 7) == 0;  // IPL==0 means enabled
}
