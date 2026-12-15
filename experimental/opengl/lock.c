#include <stdint.h>
extern void OSSpinLockLock(volatile int32_t *);
extern void OSSpinLockUnlock(volatile int32_t *);
void _os_nospin_lock_lock(volatile int32_t *p){OSSpinLockLock(p);}
void _os_nospin_lock_unlock(volatile int32_t *p){OSSpinLockUnlock(p);}
char _os_log_default[256];
int os_log_type_enabled(void *p,int t){return 0;}
void _os_log_impl(void *p,...){}
