// Q35/OVMF only. Opt-in UEFI driver for 8086:5912 at 00:02.0.
// QEMU docs/igd-assign.txt. Run before the Darwin booter, after PCI enumeration.
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef u64 (*allocfn)(u32,u32,u64,u64*);
typedef struct {u8 pad[40];allocfn alloc;} Boot;
typedef struct {u8 pad[96];Boot *bs;} System;
static void sel(u16 n){__asm__ volatile("outw %0,%1"::"a"(n),"Nd"((u16)0x510));}
static u8 byte(void){u8 b;__asm__ volatile("inb %1,%0":"=a"(b):"Nd"((u16)0x511));return b;}
static u32 be(int n){u32 x=0;while(n--)x=(x<<8)|byte();return x;}
static void out(u16 p,u32 v){__asm__ volatile("outl %0,%1"::"a"(v),"Nd"(p));}
static u32 rd(u32 reg){u32 v;out(0xcf8,0x80001000|reg);__asm__ volatile("inl %1,%0":"=a"(v):"Nd"((u16)0xcfc));return v;}
static void wr(u32 reg,u32 v){out(0xcf8,0x80001000|reg);out(0xcfc,v);}
static void logmsg(const char *s){while(*s){__asm__ volatile("outb %0,$0xe9"::"a"(*s));s++;}}
static int same(const char *a,const char*b){while(*b&&*a==*b){a++;b++;}return *a==*b;}
static u16 find(const char *name,u32 *len){
 sel(0x19);u32 n=be(4);if(n>512)return 0;
 while(n--){u32 size=be(4);u16 id=be(2);be(2);char buf[57];
  for(int i=0;i<56;i++)buf[i]=byte();buf[56]=0;
  if(same(buf,name)){*len=size;return id;}}
 return 0;
}
static u64 reserve(Boot *bs,u32 size,u32 align){
 u64 a=0xffffffff;
 if(bs->alloc(1,0,((u64)size+align-1)>>12,&a))return 0;
 return (a+align-1)&~((u64)align-1);
}
u64 entry(void* image,System* st){
 (void)image;u32 n=0,oplen=0;
 sel(0);if(be(4)!=0x51454d55)return 0;
 u16 key=find("opt/mav108",&n);if(!key||n!=1)return 0;sel(key);if(byte()!='1')return 0;
 logmsg("KBL: start\n");
 if(rd(0)!=0x59128086){logmsg("KBL: no 5912\n");return 0;}
 u16 op=find("etc/igd-opregion",&oplen),bs=find("etc/igd-bdsm-size",&n);
 if(!op||oplen<8192||oplen>131072||!bs||n!=8){logmsg("KBL: missing fw_cfg\n");return 0;}
 sel(bs);u64 size=0;for(int i=0;i<8;i++)size|=(u64)byte()<<(8*i);
 if(size<0x100000||size>0x20000000||(size&4095)){logmsg("KBL: bad size\n");return 0;}
 u64 a=reserve(st->bs,(oplen+4095)&~4095u,4096),b=reserve(st->bs,size,1<<20);
 if(!a||!b){logmsg("KBL: allocation failed\n");return 0;}
 u8 *ptr=(u8*)a;sel(op);for(u32 i=0;i<oplen;i++)ptr[i]=byte();
 const char *sig="IntelGraphicsMem";for(int i=0;i<16;i++)if(ptr[i]!=sig[i]){logmsg("KBL: bad signature\n");return 0;}
 wr(0x5c,b);wr(0xfc,a);
 if((rd(0x5c)&0xfff00000)!=b||rd(0xfc)!=a)return 0;
#ifdef KBL_32_MIB
#ifndef KBL_FULL_RESERVATION
#error "KBL_32_MIB requires KBL_FULL_RESERVATION"
#endif
 const u64 expected=0x2000000;
#else
 const u64 expected=0x4000000;
#endif
 u64 bar=rd(0x10)&0xfffffff0;
 if(rd(0x14)||bar!=0xd1000000||!(rd(4)&2)||size!=expected||b+size>0xc0000000){logmsg("KBL: skip GGTT\n");return 0;}
 volatile u64 *table=(volatile u64*)(bar+0x800000);
 // Default to the original scanout window. The accelerator may recycle
 // pages beyond it, so the isolated experiment covers the entire reservation.
#ifdef KBL_FULL_RESERVATION
 u32 pages=(u32)(size>>12);
#else
 u32 pages=4096;
#endif
 for(u32 j=0;j<pages;j++) table[j]=(b+4096ull*j)|1;
 for(u32 j=0;j<pages;j++)if(table[j]!=((b+4096ull*j)|1)){logmsg("KBL: GGTT mismatch\n");return 0;}
#ifdef KBL_FULL_RESERVATION
#ifdef KBL_32_MIB
 logmsg("KBL: 32 MiB reservation verified\n");
#else
 logmsg("KBL: 64 MiB reservation verified\n");
#endif
#endif
 logmsg("KBL: guest GGTT verified\n");
 logmsg((rd(0x5c)&0xfff00000)==b&&rd(0xfc)==a?"KBL: IGD memory and OpRegion verified\n":"KBL: register mismatch\n");return 0;
}
// Ensure a relocation directory even for position-independent code.
void* anchor=(void*)entry;
