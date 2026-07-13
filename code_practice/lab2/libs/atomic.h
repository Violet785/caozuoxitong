#ifndef __LIBS_ATOMIC_H__
#define __LIBS_ATOMIC_H__

/* SW64: use simple bit operations instead of RISC-V AMO instructions */
#define BITS_PER_LONG 64

#define BIT_MASK(nr) (1UL << ((nr) % BITS_PER_LONG))
#define BIT_WORD(nr) ((nr) / BITS_PER_LONG)

static inline void set_bit(int nr, volatile void *addr) {
    unsigned long *p = (unsigned long *)addr + BIT_WORD(nr);
    *p |= BIT_MASK(nr);
}

static inline void clear_bit(int nr, volatile void *addr) {
    unsigned long *p = (unsigned long *)addr + BIT_WORD(nr);
    *p &= ~BIT_MASK(nr);
}

static inline void change_bit(int nr, volatile void *addr) {
    unsigned long *p = (unsigned long *)addr + BIT_WORD(nr);
    *p ^= BIT_MASK(nr);
}

static inline int test_bit(int nr, volatile void *addr) {
    unsigned long *p = (unsigned long *)addr + BIT_WORD(nr);
    return (*p & BIT_MASK(nr)) != 0;
}

static inline int test_and_set_bit(int nr, volatile void *addr) {
    unsigned long *p = (unsigned long *)addr + BIT_WORD(nr);
    unsigned long mask = BIT_MASK(nr);
    int old = (*p & mask) != 0;
    *p |= mask;
    return old;
}

static inline int test_and_clear_bit(int nr, volatile void *addr) {
    unsigned long *p = (unsigned long *)addr + BIT_WORD(nr);
    unsigned long mask = BIT_MASK(nr);
    int old = (*p & mask) != 0;
    *p &= ~mask;
    return old;
}

#endif /* __LIBS_ATOMIC_H__ */
