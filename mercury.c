#include <stdio.h>
#include <stdint.h>
// Inferred x86_64 ABI. Do not follow private Sierra pointers in a 10.9 process.
// Minimal diagnostics only. No driver recovery or GPU work submission here.
void gpusGenerateCrashLog(const void *context, uint32_t first, uint32_t second) {
    (void)context;
    fprintf(stderr, "HD630 experimental GL diagnostic [%08x %08x]\n",
            (unsigned)first,(unsigned)second);
}
