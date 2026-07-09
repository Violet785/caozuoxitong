#ifndef __LIBS_SW_H__
#define __LIBS_SW_H__

/* do_div - SW64 ???????????? */
#define do_div(n, base)                                         \
    ({                                                           \
        unsigned long __res;                                     \
        __res = ((unsigned long)(n)) % (unsigned int)(base);     \
        (n) = ((unsigned long)(n)) / (unsigned int)(base);       \
        __res;                                                   \
    })

#endif /* !__LIBS_SW_H__ */
