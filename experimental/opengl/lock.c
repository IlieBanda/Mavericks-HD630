#include <stdint.h>
extern void OSSpinLockLock(volatile int32_t *);
extern void OSSpinLockUnlock(volatile int32_t *);
void _os_nospin_lock_lock(volatile int32_t *p){OSSpinLockLock(p);}
void _os_nospin_lock_unlock(volatile int32_t *p){OSSpinLockUnlock(p);}
char _os_log_default[256];
int os_log_type_enabled(void *p,int t){return 0;}
void _os_log_impl(void *p,...){}

// Sierra CVMS resolves these non-barrier operations lazily on first draw.
int32_t OSAtomicDecrement32(volatile int32_t *p) {
    return __atomic_sub_fetch(p, 1, __ATOMIC_RELAXED);
}
int32_t OSAtomicIncrement32(volatile int32_t *p) {
    return __atomic_add_fetch(p, 1, __ATOMIC_RELAXED);
}

// 13F34 lacks the 16G29 per-surface casting flag. Keep GLEngine's
// bytes-per-element validation enabled for every Mavericks surface.
int IOSurfaceAllowsPixelSizeCasting(const void *surface) {
    (void)surface;
    return 0;
}
