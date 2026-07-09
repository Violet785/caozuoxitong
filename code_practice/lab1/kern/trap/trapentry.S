#define HMC_wrtimer  0x3B
#define HMC_rti      0x3F

    .pushsection ".entry.text", "ax"
    .set noat

    .globl entInt
    .ent entInt
entInt:
    br   $27, 1f
1:  ldgp $29, 0($27)       /* 重新算 GP */
    mov  $30, $16           /* 第一个参数 = sp（trapframe 指针） */
    call $26, trap           /* 调 C 函数 */
    sys_call HMC_rti        /* 返回，HMCODE 恢复一切 */
    .end entInt

    .globl entMM; .ent entMM; entMM: sys_call HMC_rti; .end entMM
    .globl entArith; .ent entArith; entArith: sys_call HMC_rti; .end entArith
    .globl entIF; .ent entIF; entIF: sys_call HMC_rti; .end entIF
    .globl __alltraps; .ent __alltraps; __alltraps: sys_call HMC_rti; .end __alltraps
    .popsection

    .text
    .globl hmc_rdps; .ent hmc_rdps; hmc_rdps: sys_call 0x36; ret $31,($26); .end hmc_rdps
    .globl hmc_swpipl; .ent hmc_swpipl; hmc_swpipl: sys_call 0x35; ret $31,($26); .end hmc_swpipl
    .globl hmc_wrtimer; .ent hmc_wrtimer; hmc_wrtimer: sys_call HMC_wrtimer; ret $31,($26); .end hmc_wrtimer
    .globl hmc_mtinten; .ent hmc_mtinten; hmc_mtinten: sys_call 0x0F; ret $31,($26); .end hmc_mtinten
    .globl hmc_wrkgp; .ent hmc_wrkgp; hmc_wrkgp: sys_call 0x37; ret $31,($26); .end hmc_wrkgp
