#ifndef __LIBS_SW_H__
#define __LIBS_SW_H__

/* do_div */
#define do_div(n, base)                                         \
    ({                                                           \
        unsigned long __res;                                     \
        __res = ((unsigned long)(n)) % (unsigned int)(base);     \
        (n) = ((unsigned long)(n)) / (unsigned int)(base);       \
        __res;                                                   \
    })

/* 页相关的宏（原 riscv.h 中的，SW64 需要） */
#define PGSIZE          8192
#define PGSHIFT         13

#define PGROUNDUP(s)    (((s) + PGSIZE - 1) & ~(PGSIZE - 1))
#define PGROUNDDOWN(a)  (((a)) & ~(PGSIZE - 1))

#define PPN(la)         (((unsigned long)(la)) >> PGSHIFT)
#define PGOFF(la)       (((unsigned long)(la)) & (PGSIZE - 1))

#endif /* !__LIBS_SW_H__ */
