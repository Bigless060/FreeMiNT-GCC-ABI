#include <stdio.h>
int main(void){int rc=0;
extern int testO0(void); puts("patch003 O0"); rc |= testO0();
extern int testO1(void); puts("patch003 O1"); rc |= testO1();
extern int testO2(void); puts("patch003 O2"); rc |= testO2();
extern int testO3(void); puts("patch003 O3"); rc |= testO3();
extern int testOs(void); puts("patch003 Os"); rc |= testOs();
return rc;}
