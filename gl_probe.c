#include <stdio.h>
#include <dlfcn.h>
int main(int argc,char **argv){
 if(argc!=2) return 2;
 void *h=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
 if(!h){fprintf(stderr,"%s\n",dlerror());return 1;}
 puts("dlopen RTLD_NOW OK");
 const char *names[]={"gldInitializeLibrary","gldGetVersion","gldCreateShared","gldCreateContext","gldDestroyContext",0};
 for(int i=0;names[i];++i) printf("%s %s\n",names[i],dlsym(h,names[i])?"present":"missing");
 return 0;
}
