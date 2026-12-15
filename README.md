# Mavericks HD 630

English · [Русский](README.ru.md)

An experimental port of Intel HD Graphics 630 support from macOS Sierra 10.12.6 (16G29) to OS X Mavericks 10.9.5 (13F34).

**Mavericks reported Quartz acceleration on the primary 1920×1080 HD 630 display.** One WindowServer process survived 65 checks over 195 seconds in a PCI passthrough VM with local Sierra libraries and GLLLVM_NO_JIT=1. A later cold guest boot enabled Quartz at startup. Native boot is untested.

[Test 13](TEST-13.md) measured 237–238 swaps/s in a 720p OpenGL window at 1080p 240 Hz with extended displays, versus 78–79 with mirroring. Automatic monitor wake is still experimental.

## What works

| Component | Observed result |
| --- | --- |
| Display output | The installer and the installed desktop appeared on a monitor connected through a DisplayPort-to-HDMI adapter. The desktop filled the 1080p screen. |
| Framebuffer | Mavericks loaded AppleIntelKBLGraphicsFramebuffer 10.2.5. |
| Accelerator | Mavericks loaded AppleIntelKBLGraphics 10.2.5 and IOAcceleratorFamily2 311.14. IORegistry reported an active IntelAccelerator service. |
| OpenGL | KBL Graphics 4.1 passed clear/readback and ten VBO triangle runs. A separate vertex-ID shader path crashed on repeat. |
| Stability | Both 32 and 64 MiB reservation tests reached an accelerated desktop. Earlier builds hung. Long sessions and native boot are untested. |

The test machine is a Lenovo ThinkCentre M710q with a Core i5-7400T and Intel HD Graphics 630 (PCI ID `8086:5912`). The guest used Q35, OVMF, OpenCore, VFIO and a virtual VGA adapter alongside the physical GPU.

**Use an isolated test system.** The [Q35 firmware experiment](experimental/q35/) writes PCI registers and GPU page tables for a specific VM layout. Running it on bare metal or another VM configuration can corrupt memory. The [accelerator prototype](experimental/accelerator/) has incomplete diagnostics and GPU accounting. This repository provides source code and test notes. Supply your own Apple binaries. Keep the prototypes out of your working system directories.

## Test history

Reports 1–5 are in Russian. Report 6 is in English.

1. [Framebuffer linking](TEST-01.md) — Mavericks accepted the modified framebuffer and Sierra’s AppleGraphicsDeviceControl without linking the experimental bridge object.
2. [First GPU passthrough test](TEST-02.md) — the driver stalled in SafeForceWake while waiting for the GPU to acknowledge a request.
3. [Physical display output](TEST-03.md) — placing PCI BARs below 4 GiB fixed the address mismatch. Mapping the first 16 MiB of the graphics translation table (GGTT) to guest memory brought up the installer.
4. [Full HD desktop](TEST-04.md) — the installed system filled the screen after changing the OpenCore resolution from 1280×720 to 1920×1080.
5. [Accelerator and OpenGL](TEST-05.md) — forcing Mavericks IOSurface 91.1 into the boot cache restored accelerator loading. Both online displays still reported Quartz acceleration off.
6. [OpenGL and RCS diagnostics](TEST-06.md) — a 352-byte device query fails where Sierra expects 600 bytes. The matched client opens the device, but CGL still selects software rendering.
7. [OpenGL 4.1 context and PPGTT](TEST-07.md) — Intel renderer registration, failed pixel tests and an outstanding RCS write.
8. [Hardware rendering](TEST-08.md) — full GGTT reservation and 320 pixel-verified frames.
9. [Cocoa window](TEST-09.md) — visible hardware-rendered triangle on the main display and 480 center pixel checks.
10. [WindowServer and QuartzCore](TEST-10.md) — main display context acquisition and 14 matching crash signatures.
11. [Quartz acceleration](TEST-11.md) — indexed draw comparison, Mission Control and windowed rendering.
12. [Accelerated guest startup](TEST-12.md) — Quartz on the physical 1080p display at 60 Hz.

## Run the offline checks

Use macOS with Xcode tools and Python 3. Running the x86-64 bridge test on Apple Silicon requires Rosetta. Set these environment variables to absolute paths before running the commands from the repository root.

| Variable | Local input |
| --- | --- |
| `MAV` | Extracted Mavericks BaseSystemBinaries.pkg root containing mach_kernel and System/Library/Extensions |
| `SIERRA` | Extracted Sierra Essentials.pkg root |
| `GL` | Sierra AppleIntelKBLGraphicsGLDriver executable inside the bundle |
| `MERCURY` | Mavericks libGPUSupportMercury.dylib |

~~~sh
sh build.sh
python3 audit.py "$MAV" "$SIERRA"
sh gl.sh "$GL" "$MERCURY"
# Replace gl-test.XXXXXXXX with the directory printed by gl.sh.
python3 check_gl.py gl-test.XXXXXXXX "$MERCURY"
~~~

These commands test the bridge and inspect binary bindings. They do not install drivers or boot a VM. Modifying the test copies invalidates their original signatures.

## Compatibility notes

### Framebuffer

[audit.txt](audit.txt) records virtual table offsets. Two Sierra extensions reference IOService::init in 18 slots at offsets 0x258 and 0x400. Mavericks uses inherited IORegistryEntry::init overloads there. [bridge.S](bridge.S) tests forwarding to those methods and supplies an LLVM profiling marker. The successful framebuffer build used [profile_marker.py](profile_marker.py) without bridge.o.

Matching slots alone cannot establish ABI compatibility. [Sierra’s IOService initialization](https://github.com/apple-oss-distributions/xnu/blob/xnu-3789.70.16/iokit/Kernel/IOService.cpp#L490-L545) allocates ExpansionData and interruptStatisticsLock. The inherited Mavericks methods skip those allocations. Private field access and cleanup still need review.

### Earlier Mavericks loader test

Replacing Mercury wholesale adds two dependencies, IOAccelContextSetBackgroundRendering and IOAccelGLContextSubmitDataBuffersExt2. [gl.sh](gl.sh) instead builds an x86-64 test copy with an adapter loaded through `@loader_path`. Mavericks supplies 44 of 45 Mercury imports. The adapter supplies a minimal gpusGenerateCrashLog diagnostic. It does not reproduce Sierra’s crash reports.

[gl_probe.c](gl_probe.c) checks dynamic loading and symbol lookup. [all_gpu.c](all_gpu.c) enumerates renderers across all display masks and requests an accelerated OpenGL 3.2 Core context. The earlier Mavericks loader run found only renderer `0x1020400` with acceleration disabled. The test stopped before pixel readback.

## Next steps

- Check for RCS regressions across cold boots and sustained workloads.
- Isolate the repeat draw crash with gl_VertexID.
- Verify longer compositor sessions and clean service shutdown. Test application compatibility separately.
- Test display reconnection and resolution changes after boot.
