#include <IOKit/IOKitLib.h>
#include <stdio.h>
#include <stdint.h>
int main(void){
 io_service_t s=IOServiceGetMatchingService(0,IOServiceMatching("IntelAccelerator"));
 if(!s)return 1;
 size_t sizes[]={0x160,0x258};
 for(unsigned i=0;i<2;i++){
  io_connect_t c=0;
  kern_return_t r=IOServiceOpen(s,mach_task_self(),5,&c);
  if(r){printf("open failed %#x\n",r);return 2;}
  uint64_t buf[0x258/8]={0};
  size_t n=sizes[i];
  r=IOConnectCallStructMethod(c,2,NULL,0,buf,&n);
  printf("type=5 selector=2 capacity=%zu returned=%zu result=%#x\n",sizes[i],n,r);
  IOServiceClose(c);
 }
 IOObjectRelease(s);
}
