// Test only the observed x86_64 Mavericks IOAccelerator ABI.
#include <IOKit/IOKitLib.h>
#include <stdio.h>
#include <dlfcn.h>
#include <stdint.h>
int main(void) {
    setbuf(stdout, NULL);
    void *lib=dlopen("/System/Library/PrivateFrameworks/IOAccelerator.framework/Versions/A/IOAccelerator",RTLD_NOW|RTLD_LOCAL);
    if(!lib){puts(dlerror());return 2;}
    void *(*create)(io_service_t)=dlsym(lib,"IOAccelDeviceCreate");
    int (*config)(void*,void*,void*,void*,void*,void*)=dlsym(lib,"IOAccelDeviceGetConfig64");
    void (*release)(void*)=dlsym(lib,"IOAccelDeviceRelease");
    if(!create||!config||!release)return 3;
    io_service_t s=IOServiceGetMatchingService(0,IOServiceMatching("IntelAccelerator"));
    if(!s){puts("No IntelAccelerator service");return 4;}
    void *d=create(s);
    printf("IOAccelDeviceCreate %s\n",d?"OK":"NULL");
    if(!d)return 5;
    uint64_t out[5]={0};
    int r=config(d,out,out+1,out+2,out+3,out+4);
    printf("GetConfig64 %#x values %llx %llx %llx %llx %llx\n",r,out[0],out[1],out[2],out[3],out[4]);
    release(d); IOObjectRelease(s);
    return r!=0;
}
