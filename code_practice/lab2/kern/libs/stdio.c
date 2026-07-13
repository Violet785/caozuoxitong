#include <defs.h>
#include <stdio.h>

/* ?????????? 0x700000???????? 0xffffffff80700000 */
#define KERNEL_PRINT_BASE 0xffffffff80700000UL
#define KERNEL_PRINT_SIZE (1024 * 1024)  /* 1MB */
static char *print_buf = (char *)KERNEL_PRINT_BASE;
static int print_offset = 0;

/* HIGH level console I/O */

/* *
 * cputch - ??????????
 * */
static void cputch(int c, int *cnt) {
    if (print_offset < KERNEL_PRINT_SIZE - 1) {
        print_buf[print_offset++] = (char)c;
        print_buf[print_offset] = '\0';
    }
    if (c == '\n') {
        if (print_offset < KERNEL_PRINT_SIZE - 1) {
            print_buf[print_offset++] = '\r';
            print_buf[print_offset] = '\0';
        }
    }
    (*cnt)++;
}

/* *
 * vcprintf - format a string and writes it to stdout
 * */
int vcprintf(const char *fmt, va_list ap) {
    int cnt = 0;
    vprintfmt((void *)cputch, &cnt, fmt, ap);
    return cnt;
}

/* *
 * cprintf - formats a string and writes it to stdout
 * */
int cprintf(const char *fmt, ...) {
    va_list ap;
    int cnt;
    va_start(ap, fmt);
    cnt = vcprintf(fmt, ap);
    va_end(ap);
    return cnt;
}

/* cputchar - writes a single character to stdout */
void cputchar(int c) {
    int cnt = 0;
    cputch(c, &cnt);
}

/* *
 * cputs- writes the string pointed by @str
 * */
int cputs(const char *str) {
    int cnt = 0;
    char c;
    while ((c = *str++) != '\0') {
        cputch(c, &cnt);
    }
    cputch('\n', &cnt);
    return cnt;
}

/* getchar - ???????????? */
int getchar(void) {
    return 0;
}
