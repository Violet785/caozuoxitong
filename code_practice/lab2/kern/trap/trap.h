#ifndef __KERN_TRAP_TRAP_H__
#define __KERN_TRAP_TRAP_H__

#include <defs.h>

/* SW64 通用寄存器结构体 */
struct pushregs {
    uintptr_t r0;  uintptr_t r1;  uintptr_t r2;  uintptr_t r3;
    uintptr_t r4;  uintptr_t r5;  uintptr_t r6;  uintptr_t r7;
    uintptr_t r8;  uintptr_t r9;  uintptr_t r10; uintptr_t r11;
    uintptr_t r12; uintptr_t r13; uintptr_t r14; uintptr_t r15;
    uintptr_t r16; uintptr_t r17; uintptr_t r18; uintptr_t r19;
    uintptr_t r20; uintptr_t r21; uintptr_t r22; uintptr_t r23;
    uintptr_t r24; uintptr_t r25; uintptr_t r26; uintptr_t r27;
    uintptr_t r28; uintptr_t r29; uintptr_t r30;
};

/* SW64 中断栈帧 */
struct trapframe {
    struct pushregs gpr;
    uintptr_t ps;       /* 处理器状态 */
    uintptr_t pc;       /* 程序计数器（RISC-V 的 epc） */
    uintptr_t gp;       /* 全局指针，由 HMCODE 保存恢复 */
    uintptr_t cause;    /* 异常原因 */
    uintptr_t badvaddr; /* 出错地址 */
};

void trap(struct trapframe *tf);
void print_trapframe(struct trapframe *tf);
void print_regs(struct pushregs *gpr);

#endif
void idt_init(void);
