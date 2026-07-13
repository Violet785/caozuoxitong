#ifndef __KERN_MM_MEMLAYOUT_H__
#define __KERN_MM_MEMLAYOUT_H__

#define PGSIZE          8192
#define PGSHIFT         13
#define KSTACKSIZE      16384

#define PHYSICAL_MEMORY_END         0x88000000
#define PHYSICAL_MEMORY_OFFSET      0xFFFFFFFF00000000UL
#define KERNBASE            0xFFFFFFFF80910000
#define KMEMSIZE            0x2000000
#define KERNTOP             (KERNBASE + KMEMSIZE)
#define P2V(x)              ((x) + PHYSICAL_MEMORY_OFFSET)
#define V2P(x)              ((x) - PHYSICAL_MEMORY_OFFSET)

#define PG_reserved  0
#define PG_property  1

#ifndef __ASSEMBLER__
#include <defs.h>
#include <list.h>

struct Page {
    int ref;
    uint64_t flags;
    unsigned int property;
    list_entry_t page_link;
};

typedef struct {
    list_entry_t free_list;
    unsigned int nr_free;
} free_area_t;

#define SetPageReserved(page)       set_bit(PG_reserved, &((page)->flags))
#define ClearPageReserved(page)     clear_bit(PG_reserved, &((page)->flags))
#define PageReserved(page)          test_bit(PG_reserved, &((page)->flags))
#define SetPageProperty(page)       set_bit(PG_property, &((page)->flags))
#define ClearPageProperty(page)     clear_bit(PG_property, &((page)->flags))
#define PageProperty(page)          test_bit(PG_property, &((page)->flags))
#define le2page(le, member)         to_struct((le), struct Page, member)

#endif /* !__ASSEMBLER__ */
#endif /* !__KERN_MM_MEMLAYOUT_H__ */
