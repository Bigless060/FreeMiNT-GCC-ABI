#include <stdarg.h>
#include "abi-units.h"
struct abi_pair abi_transform(struct abi_pair p, long add) { p.a+=add; p.b-=3; p.c+=1; return p; }
long abi_variadic(int n, ...) {
    va_list ap; long sum=0; int i;
    va_start(ap,n); for (i=0;i<n;i++) sum += va_arg(ap,long); va_end(ap); return sum;
}
unsigned abi_bits_value(struct abi_bits b) { return b.a*100u+b.b; }
