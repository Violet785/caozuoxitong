#define DRAM_BASE 0x80000000
#include <best_fit_pmm.h>
#include <defs.h>
#include <error.h>
#include <memlayout.h>
#include <mmu.h>
#include <pmm.h>
#include <stdio.h>
#include <string.h>
#include <../sync/sync.h>

const struct pmm_manager *pmm_manager;

static void check_alloc_page(void);

static void init_pmm_manager(void) {
    pmm_manager = &best_fit_pmm_manager;
    cprintf("memory management: %s\n", pmm_manager->name);
    pmm_manager->init();
}

static void init_memmap(struct Page *base, size_t n) { pmm_manager->init_memmap(base, n); }

struct Page *alloc_pages(size_t n) { return pmm_manager->alloc_pages(n); }

void free_pages(struct Page *base, size_t n) { pmm_manager->free_pages(base, n); }

size_t nr_free_pages(void) { return pmm_manager->nr_free_pages(); }

struct Page *pages;
size_t npage;
const size_t nbase = DRAM_BASE / PGSIZE;
uint64_t va_pa_offset;

static void page_init(void) {
    va_pa_offset = PHYSICAL_MEMORY_OFFSET;
    uint64_t mem_begin = DRAM_BASE;
    uint64_t mem_size = PHYSICAL_MEMORY_END - DRAM_BASE;
    uint64_t mem_end = PHYSICAL_MEMORY_END;
    cprintf("physcial memory map:\n");
    cprintf("  memory: 0x%016lx, [0x%016lx, 0x%016lx].\n", mem_size, mem_begin, mem_end - 1);
    uint64_t maxpa = mem_end;
    if (maxpa > KERNTOP) maxpa = KERNTOP;
    extern char end[];
    npage = maxpa / PGSIZE;
    cprintf("  npage=%ld nbase=%ld\n", npage, nbase);
    pages = (struct Page *)ROUNDUP((void *)end, PGSIZE);
    cprintf("  pages=%p\n", pages);
    for (size_t i = 0; i < npage - nbase; i++) SetPageReserved(pages + i);
    uintptr_t freemem = PADDR((uintptr_t)pages + sizeof(struct Page) * (npage - nbase));
    cprintf("  freemem=0x%lx\n", freemem);
    mem_begin = ROUNDUP(freemem, PGSIZE);
    mem_end = ROUNDDOWN(mem_end, PGSIZE);
    if (freemem < mem_end) {
        cprintf("  init_memmap: start=0x%lx, pages=%ld\n", mem_begin, (mem_end - mem_begin) / PGSIZE);
        init_memmap(pa2page(mem_begin), (mem_end - mem_begin) / PGSIZE);
    }
    cprintf("  page_init done, nr_free=%ld\n", nr_free_pages());
}

void pmm_init(void) {
    init_pmm_manager();
    page_init();
        check_alloc_page();
}

static void check_alloc_page(void) {
    pmm_manager->check();
    cprintf("check_alloc_page() succeeded!\n");
}
// dummy
