// x86_64 Mach-O prototype for the two inherited Mavericks virtual slots.
// Tail jumps preserve this, arguments, the caller's stack and return value.
// These are NOT implementations of Sierra's private ExpansionData.
.text
.globl __ZN9IOService4initEP12OSDictionary
__ZN9IOService4initEP12OSDictionary:
 jmp __ZN15IORegistryEntry4initEP12OSDictionary
.globl __ZN9IOService4initEP15IORegistryEntryPK15IORegistryPlane
__ZN9IOService4initEP15IORegistryEntryPK15IORegistryPlane:
 jmp __ZN15IORegistryEntry4initEPS_PK15IORegistryPlane
// LLVM profiling data marker, not a function. No profiling runtime.
.data
.p2align 2
.globl ___llvm_profile_runtime
___llvm_profile_runtime:
 .long 0
