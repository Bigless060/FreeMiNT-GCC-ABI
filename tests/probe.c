#include <stdint.h>
#include <stdio.h>
static inline unsigned fpcr(void){
 unsigned r; __asm__ volatile ("fmove.l %%fpcr,%0":"=d"(r));return r;
}
int main(void){
 volatile int32_t n=-16777219;
 volatile double d=-123.75, u=321.75, y=0x1.fffffffffffffp62;
 volatile uint64_t j=UINT64_C(9007199254740993);
 unsigned bad[7]={0},start=fpcr();
 for(int i=0;i<256;i++){
   volatile float s=(float)n;
   volatile double z=(double)j;
   int64_t a=(int64_t)d,b=(int64_t)y;
   uint64_t c=(uint64_t)u;
   if(i==0||i==255) printf("i=%d fpcr=%08x low32=%08lx,%08lx,%08lx\n",i,fpcr(),(unsigned long)a,(unsigned long)b,(unsigned long)c);
   bad[0]+=(float)n!=-16777220.f;
   bad[1]+=s!=-16777220.f;
   bad[2]+=(double)j!=0x1p53;
   bad[3]+=z!=0x1p53;
   bad[4]+=a!=-123;
   bad[5]+=b!=INT64_MAX-1023;
   bad[6]+=c!=321;
 }
 unsigned sum=0;
 printf("fpcr=%08x/%08x\n",start,fpcr());
 for(int i=0;i<7;i++){printf("error[%d]=%u\n",i,bad[i]);sum+=bad[i];}
 printf("CHECKS=1792\nFAILURES=%u\n",sum);
 return sum!=0;
}
