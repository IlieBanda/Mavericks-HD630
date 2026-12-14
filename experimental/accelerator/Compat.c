// Q35 isolated link lab only. No private entitlement is granted.
// Only the two test consumers import these namespaced symbols.
#include <mach/kmod.h>
extern int printf(const char *,...);
static kern_return_t start(kmod_info_t *k, void *p) {
    printf("MavAccel: link lab started\n");
    return 0;
}
static kern_return_t stop(kmod_info_t *k, void *p) {return 0;}
KMOD_EXPLICIT_DECL(org.mavlab.Compat,"1.0.0",start,stop)
unsigned long ma_log[32] __attribute__((aligned(64)));
volatile unsigned ma_logs, ma_descs, ma_times;
void ma_emit(void) { __atomic_fetch_add(&ma_logs,1,__ATOMIC_RELAXED); }
int ma_desc(void) { __atomic_fetch_add(&ma_descs,1,__ATOMIC_RELAXED); return 0; }
int ma_time(void) { __atomic_fetch_add(&ma_times,1,__ATOMIC_RELAXED); return 0; }
void *ma_ent(void *task,const char *name) {return 0;}
/* No binary serializer on 13F34. The memory info client must deny first.
   Provide a valid OSSerialize object for the constructor ABI only. */
extern void *xml(unsigned) __asm__("__ZN11OSSerialize12withCapacityEj");
void *ma_ser(unsigned n,void *a,void *b) {return xml(n);}
