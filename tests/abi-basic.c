/* ABI-001: MiNT m68k integer data model and calls; no subprocesses. */
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct item { unsigned char c; unsigned long n; unsigned short s; };
struct pair { long a, b; };
static volatile long input = 17;
static struct pair make_pair(long n) { struct pair x; x.a=n; x.b=n+9; return x; }
static long sum(unsigned count, ...) {
    va_list ap; long x = 0; unsigned i;
    va_start(ap, count); for (i=0;i<count;i++) x += va_arg(ap, long); va_end(ap); return x;
}
int main(void) {
    struct pair p = make_pair(input), q;
    memcpy(&q, &p, sizeof q);
    printf("char=%lu short=%lu int=%lu long=%lu ptr=%lu item=%lu n_off=%lu s_off=%lu\n",
        (unsigned long)sizeof(char), (unsigned long)sizeof(short), (unsigned long)sizeof(int),
        (unsigned long)sizeof(long), (unsigned long)sizeof(void *), (unsigned long)sizeof(struct item),
        (unsigned long)offsetof(struct item,n), (unsigned long)offsetof(struct item,s));
    if (sizeof(char)!=1 || sizeof(short)!=2 || sizeof(int)!=4 || sizeof(long)!=4 || sizeof(void *)!=4) return 1;
    if (q.a!=17 || q.b!=26 || sum(3, q.a, q.b, (long)-5)!=38) return 2;
    puts("ABI-001 PASS"); return 0;
}
