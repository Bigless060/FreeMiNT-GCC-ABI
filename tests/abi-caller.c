#include <stdio.h>
#include <stddef.h>
#include "abi-units.h"
static volatile long input=12345;
int main(void) {
    struct abi_pair a,b; struct abi_bits bits;
    a.a=input; a.b=-22; a.c=40;
    bits.a=5; bits.b=17;
    b=abi_transform(a,44);
    if(b.a!=12389 || b.b!=-25 || b.c!=41) { puts("ABI-002 struct FAIL"); return 1; }
    if(abi_variadic(3,(long)11,(long)-20,(long)42)!=33) { puts("ABI-002 vararg FAIL"); return 2; }
    if(abi_bits_value(bits)!=517) { puts("ABI-002 bitfield FAIL"); return 3; }
    printf("ABI-002 size=%lu a=%lu b=%lu c=%lu\n",(unsigned long)sizeof a,(unsigned long)offsetof(struct abi_pair,a),(unsigned long)offsetof(struct abi_pair,b),(unsigned long)offsetof(struct abi_pair,c));
    puts("ABI-002 PASS"); return 0;
}
