# Test 11 — Accelerated WindowServer on the HD 630

Mavericks 13F34, Sierra 16G29 graphics components, Q35 guest with the physical HD 630. The first run used the full 64 MiB reservation from [Test 08](TEST-08.md).

## Isolated reproduction

The failing call in [Test 10](TEST-10.md) returns to GLEngine at offset 0xd267f. Sierra libCVMSPluginSupport checks the exact string value 1 for GLLLVM_NO_JIT. The [indexed test](index_probe.c) requests an accelerated legacy context without recovery. It alternates red and green quads over blue and reads the center pixel after each of 120 draws. Every case ran in a fresh process, three times per configuration.

| Vertex data | Index data | NO_JIT=0 passes | NO_JIT=1 passes |
| --- | --- | ---: | ---: |
| Client | Client | 1/3 | 3/3 |
| VBO | Client | 3/3 | 3/3 |
| Client | Element buffer | 0/3 | 3/3 |
| VBO | Element buffer | 3/3 | 3/3 |

All five failures had the same named frame as the compositor, glDrawRangeElements_IMM_Exec + 1168. Disabling this JIT path is a workaround. The precise incompatible code generation or data layout remains unknown. The [probe runner](experimental/opengl/run.sh) now sets GLLLVM_NO_JIT=1 locally. Use `sh run.sh index` in the output directory from the [builder](experimental/opengl/build.sh).

## Desktop

A temporary WindowServer job used the same root-owned libraries as the first Test 10 trial, with GLLLVM_NO_JIT=1 added to its environment. No draw redirection library was loaded. The job was supervised and time-limited on a disposable snapshot.

- A separate, unmodified client reported CGDisplayUsesOpenGLAcceleration true on the main 1920×1080 display and false on virtual VGA. The stock client still found no accelerated CGL formats for its own drawing. The Sierra library set exposed legacy 2.1 and core 4.1 on the main display.
- Mission Control was visible. A Cocoa GL window passed 240 center samples. The offscreen suite passed both clear tests and all 131072 RGBA comparisons across 32 frames.
- All 65 scheduled PID samples over approximately 195 seconds matched. No GPU hang or restart was logged. Display offset and output-size warnings persisted. No long-term or frame-rate claim is implied.
- At scheduled teardown launchd killed the outgoing compositor after its 20-second exit timeout. The stock desktop returned with Quartz off. The VM shut down normally and was restored to its pre-test snapshot.

Do not install these libraries globally. A VM boot with a virtual graphics adapter and guest-reserved memory is not a native firmware test.

## Matching the Lenovo's 32 MiB reservation

The host reported a 32 MiB graphics reservation. QEMU previously supplied 64 MiB. A separate Q35 build used x-igd-gms=1 and verified 8192 guest GGTT pages. This module must never be used on bare metal.

The first 32 MiB boot with an OpenCore search/replace entry panicked at the framebuffer's minimum stolen memory check. Patch application was not confirmed. The halted guest was stopped and restored. A second boot used a separate copy of the framebuffer with the 0x59120000 record's 38 MiB field set to 30 MiB. The driver's minimum check remained intact. The [copy helper](experimental/accelerator/profile32.py) takes an input and new output kext directory. It changes the original signature's covered bytes. The modified copy belongs only in an isolated test environment.

The second boot reached 1080p, enabled Quartz on the main display and passed both FBO checks, the 32-frame GLSL test and all 240 window center samples. During the window test, two distinct display plane B surface bases both yielded the expected triangle color 0xff8c87c0 and background 0xff081226 at sampled coordinates. Mission Control opened and returned. These observations concern the GPU's scanout buffers, not a photograph of the physical monitor.

The same WindowServer PID appeared in all 65 samples on the 32 MiB configuration. The serial log contained no GPU hang or restart messages. The 20-second service exit timeout recurred during scheduled teardown. The accelerated configuration has not been installed as the default. Neither test establishes cold boot on Lenovo firmware, a stable logout path or support for arbitrary OpenGL applications.
