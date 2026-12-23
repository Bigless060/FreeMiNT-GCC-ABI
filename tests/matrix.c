#include <stdio.h>
#include <stdint.h>
#include <float.h>
#include <string.h>
#define C __attribute__((cdecl,noipa))
#define F __attribute__((fastcall,noipa))
#define PAIR(T,n) C T c##n(T x){return x;} static F T f##n(T x){return x;}
static PAIR(int32_t,i)
static PAIR(uint64_t,q)
static PAIR(float,s)
static PAIR(double,d)
static PAIR(long double,x)
static PAIR(void*,p)
#define CHECK(e) do { ++count; if(!(e)){++bad;puts("FAIL " #e);} }while(0)
#define FROM(n,T,V,S,D,X) volatile T n=V; CHECK((float)n==(S)); CHECK((double)n==(D)); CHECK((long double)n==(X))
#define BACK(n,T) volatile T n=-123.75L,n##u=321.75L; CHECK((int32_t)n==-123); CHECK((uint32_t)n##u==321); CHECK((int64_t)n==-123); CHECK((uint64_t)n##u==321)
int ENTRY(void){
 unsigned count=0,bad=0;
 int token=42;
 CHECK(ci(fi(INT32_MIN))==INT32_MIN);
 CHECK(fq(cq(UINT64_C(0x1234567887654321)))==UINT64_C(0x1234567887654321));
 CHECK(cp(fp(&token))==&token);
 CHECK(fp(cp(&token))==&token);
 CHECK(cs(fs(-1.25f))==-1.25f);
 CHECK(fd(cd(0x1.0000000000001p0))==0x1.0000000000001p0);
 CHECK(cx(fx(-1.5L))==-1.5L);
 CHECK(fx(cx(1.25L))==1.25L);
 CHECK(strlen((const char *)fp(cp((void*)"mint")))==4);
 FROM(a,int32_t,INT32_MIN,-0x1p31f,-0x1p31,-0x1p31L);
 FROM(b,uint32_t,UINT32_MAX,0x1p32f,4294967295.,4294967295.L);
 FROM(c,int32_t,-16777219,-16777220.f,-16777219.,-16777219.L);
 FROM(d,uint32_t,16777217,16777216.f,16777217.,16777217.L);
 FROM(e,int64_t,INT64_MIN,-0x1p63f,-0x1p63,-0x1p63L);
 FROM(g,uint64_t,UINT64_MAX,0x1p64f,0x1p64,18446744073709551615.L);
 FROM(h,int64_t,INT64_MAX,0x1p63f,0x1p63,9223372036854775807.L);
 FROM(j,uint64_t,UINT64_C(9007199254740993),0x1p53f,0x1p53,9007199254740993.L);
 FROM(k,int64_t,-INT64_C(9007199254740995),-0x1p53f,-9007199254740996.,-9007199254740995.L);
 BACK(l,float); BACK(m,double); BACK(r,long double);
 volatile double y=0x1.fffffffffffffp62,z=0x1.fffffffffffffp63;
 CHECK((int64_t)y==INT64_MAX-1023); CHECK((uint64_t)z==UINT64_MAX-2047);
 volatile long double t=0x1p63L;
 CHECK((uint64_t)t==UINT64_C(0x8000000000000000));
 volatile float w=-0x1p31f;
 CHECK((int32_t)w==INT32_MIN);
 printf("CHECKS=%u\nFAILURES=%u\n",count,bad);
 return bad!=0;
}
