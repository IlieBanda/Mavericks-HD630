# OpenGL device creation and RCS hang analysis

The installed 13F34 test VM uses a physical HD 630, Sierra IOAcceleratorFamily2 311.14 and the Sierra KBL accelerator. All experiments with the private userspace framework below were confined to test processes. The framebuffer-only desktop runs separately.

## First reproducible OpenGL failure

Mavericks Mercury calls IOAccelDeviceCreate during graphics driver initialization. IOServiceOpen on the registered IntelAccelerator service succeeded with type 5. The first call to get device information failed. The two versions of IOAccelerator.framework request different output sizes for selector 2. [config_probe.c](config_probe.c) repeats the calls with independent connections and the exact sizes used by the two frameworks.

| Client layout | Requested bytes | Result |
| --- | ---: | --- |
| Mavericks | 352 (0x160) | 0xe00002c2, bad argument |
| Sierra | 600 (0x258) | 0, success |

With the stock client, IOAccelDeviceCreate returned NULL. Loading a local copy of the Sierra framework initially failed on missing kdebug_trace. The test process used [accel_user.c](accel_user.c) to discard tracing events and provide experimental legacy spin locks. These do not implement unfair lock ownership or priority semantics. Never install this adapter globally.

With Sierra IOAccelerator.framework and the adapter, [device_probe.c](device_probe.c) returned a device and GetConfig64 succeeded. With Sierra Mercury as well, the CGL process completed the following observed exchanges without an IOKit error.

| Selector | Output bytes |
| ---: | ---: |
| 2 | 600 |
| 0 | 40 |
| 7 | 24 |
| 9 | 187 |
| 10 | 88 |

CGL still reported only 0x1020400 with accelerated=0. Both display masks (1 and 4) reported Quartz off. An accelerated OpenGL 3.2 context could not be created. This narrows the next investigation to GLD renderer registration, version negotiation and device capabilities. It does not prove which of these fails. The CGL test used process-local library overrides, so WindowServer continued to use its original libraries.

Build the probes with Xcode on macOS. Run only on an isolated test guest with this driver pair. The private ABI was inferred from these builds.

~~~sh
for name in device_probe config_probe; do
  xcrun clang -target x86_64-apple-macos10.9 -framework IOKit -framework CoreFoundation "$name.c" -o "$name"
done
~~~

## Render command streamer

Run `python3 rcs_report.py serial.log` on a local Intel hang dump. Three boots, including one without the KBL GL bundle, reproduced the same first hang on hardware context 5. Live MMIO sampling also confirmed HEAD=0x1f4, TAIL=0x210, ACTHD=0x1f4 and IPEHR=0x7a000004. The ring base varied between 0x400ab000 and 0x4045c000. One later context 6 dump had HEAD=TAIL=0xb0 and a different instruction header.

The six words at the first stalled head were identical across the three boots.

~~~
7a000004 00104598 40001200 00000000 00000006 00000000
~~~

Using the [i915 command definitions](https://github.com/torvalds/linux/blob/v6.12/drivers/gpu/drm/i915/gt/intel_gpu_commands.h), this is PIPE_CONTROL with CS stall and a post-sync immediate write of 6 to 0x40001200. The global GTT flag is clear. A valid GGTT entry at the same numeric address cannot establish the mapping in the active per-process address space. The preceding PIPE_CONTROL also requests a write at 0x40000000. The dump establishes a repeated stall location, not the cause. The next check is the active context’s page-table mapping for both destinations and the preceding synchronization sequence. The tests did not skip GPU waits or disable IOMMU.
