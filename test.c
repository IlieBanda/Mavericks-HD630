#include <stdio.h>
#include <stdbool.h>
extern int __llvm_profile_runtime;
extern bool initD(void*,void*) __asm__("__ZN9IOService4initEP12OSDictionary");
extern bool initP(void*,void*,void*) __asm__("__ZN9IOService4initEP15IORegistryEntryPK15IORegistryPlane");
bool mockD(void*,void*) __asm__("__ZN15IORegistryEntry4initEP12OSDictionary");
bool mockP(void*,void*,void*) __asm__("__ZN15IORegistryEntry4initEPS_PK15IORegistryPlane");
static int a,b,c,count;
bool mockD(void*x,void*y){count++;return x==&a && y==&b;}
bool mockP(void*x,void*y,void*z){count++;return x==&a && y==&b && z==&c;}
int main(void){
 if(!initD(&a,&b)||initD(&b,&a)||!initP(&a,&b,&c)||initP(&a,&c,&b)||count!=4||__llvm_profile_runtime!=0)return 1;
 puts("PASS x86_64: both dispatch paths, arguments, true/false returns, marker");
}
