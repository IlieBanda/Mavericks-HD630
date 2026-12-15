from pathlib import Path
src=Path('IGD.c').read_text()
target='(volatile u64*)(bar+0x800000)'
assert src.count(target)==1
src=src.replace(target,'mock_table')
a=src.index('static void sel')
b=src.index('static int same')
src=src[:a]+r'''
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <assert.h>
static volatile u64 mock_table[16385];
static int pos,id;static u32 regs[64];
static u8 dir[196],sizebuf[8],opbuf[8192];
static void sel(u16 n){pos=0;id=n;}
static u8 byte(void){switch(id){case 0:return "QEMU"[pos++];case 25:return dir[pos++];case 0x20:return '1';case 0x21:return opbuf[pos++];case 0x22:return sizebuf[pos++];default:abort();}}
static u32 be(int n){u32 x=0;while(n--)x=(x<<8)|byte();return x;}
static u32 rd(u32 reg){return regs[reg/4];}
static void wr(u32 reg,u32 v){assert(reg==92||reg==252);regs[reg/4]=v;}
static void logmsg(const char *s){fputs(s,stdout);}
static u64 reserve_sim(u32 type,u32 mem,u64 pages,u64*addr){
 assert(type==1&&mem==0&&*addr==0xffffffff);
 static u64 base=0x20000000; base+=0x10000000; void *p=mmap((void*)base,pages*4096,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 if(p==MAP_FAILED)return 1;
 if((u64)p>0xffffffff)return 1; *addr=(u64)p;return 0;
}
static void add(int i,const char *name,int len){
 u8 *r=dir+4+64*i;r[2]=len>>8;r[3]=len;r[5]=32+i;strcpy((char*)r+8,name);
}
''' +src[b:]+r'''
int main(){
 Boot bs={.alloc=reserve_sim};System st={.bs=&bs};
 dir[3]=3;add(0,"opt/mav108",1);add(1,"etc/igd-opregion",8192);add(2,"etc/igd-bdsm-size",8);
 entry(0,&st);assert(!regs[23]&&!regs[63]);
 regs[0]=0x59128086;entry(0,&st);assert(!regs[23]&&!regs[63]);
#ifdef KBL_32_MIB
 sizebuf[3]=2;
#else
 sizebuf[3]=4;
#endif
 entry(0,&st);assert(!regs[23]&&!regs[63]);
 regs[4]=0xd1000000;regs[1]=2;
 memcpy(opbuf,"IntelGraphicsMem",16);entry(0,&st);
 assert(regs[23]&&regs[63]&&!(regs[23]%1048576)&&!(regs[63]%4096));
#ifdef KBL_32_MIB
 const u32 count=8192;
#elif defined(KBL_FULL_RESERVATION)
 const u32 count=16384;
#else
 const u32 count=4096;
#endif
 for(u32 j=0;j<count;j++)assert(mock_table[j]==((regs[23]+4096ull*j)|1));
 for(u32 j=count;j<=16384;j++)assert(!mock_table[j]);
 assert(!memcmp((void*)(u64)regs[63],opbuf,8192));puts("PASS");
}
'''
Path('mock.c').write_text(src)
