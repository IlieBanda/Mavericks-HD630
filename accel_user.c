// Process-local Mavericks experiment. Trace events are discarded.
// Legacy spin locks lack the priority and ownership semantics of unfair locks.
#include <stdint.h>
extern void OSSpinLockLock(volatile int32_t *);
extern void OSSpinLockUnlock(volatile int32_t *);
void os_unfair_lock_lock(volatile int32_t *p){OSSpinLockLock(p);}
void os_unfair_lock_unlock(volatile int32_t *p){OSSpinLockUnlock(p);}
int kdebug_trace(uint32_t code,...){return 0;}
uint64_t kdebug_trace_string(uint32_t code,uint64_t id,const char *s){return 0;}
