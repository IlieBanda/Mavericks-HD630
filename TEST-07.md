# Test 07 — KBL OpenGL context and first RCS stall

Mavericks 13F34, Sierra 16G29 graphics components, x86-64, passed-through HD 630. The isolated probes created an Intel context. Neither probe obtained a correct pixel. Quartz reported no acceleration on the main display.

## Registration

Mavericks libGFXShared checks the internal GLD version at 0x215d, 0x216a and 0x2177 and branches to the disconnect path at 0x2211 on mismatch. It expects 4.1.14. The Sierra KBL driver's gldGetVersion reports 4.1.17. These numbers describe a private interface, separate from the public OpenGL version.

With the bundle metadata present and the Mavericks loader, the original version yielded software only. Advertising 4.1.14 in a diagnostic copy exposed the Intel renderer and a 3.2 context, but the texture limit was 16 and readback crashed in libGLImage. Do not use that workaround.

Using Sierra's libGFXShared, GLEngine, image and compiler support libraries, IOAccelerator and Mercury together preserved the original driver version. The probe requested an accelerated Core context with recovery disabled.

| Check | Result |
| --- | --- |
| Renderer | 0x1024501, mask 0x1c, accelerated 1 |
| GL strings | KBL Graphics, 4.1 INTEL-10.25.17 |
| Maximum texture dimension | 16384 |
| 64×64 clear and readback | Failed |
| 16×16 RGBA8 renderbuffer | GL_FRAMEBUFFER_COMPLETE (0x8cd5) |
| Center pixel after magenta clear and glFinish | Expected 255 0 255 255, got 0 0 0 0 with GL_NO_ERROR |
| Guest RAM | Same failure with 3072 and 2048 MiB |

## GPU address translation

The early capture loop waited for the first observed RCS HEAD 0x1f4 and TAIL 0x210. Two samples 200 ms apart showed context 5 and IPEHR 0x7a000004. The sampled registers were stable across both four-level walks. The capture was live, so it cannot exclude an earlier unobserved reset.

- GGTT and PPGTT agreed at 0x40000000 and 0x40001200. The latter's low word remained 5. The queued PIPE_CONTROL write of 6 was still missing.
- Both walks at 0x40100000 yielded entry 0x243b15b00f, encoding page 0x243b15b000 outside the 2 GiB guest RAM. Entries at offsets 0xf000 and 0x38000 advanced by the corresponding page counts. This pattern was already present at the first sampled stall.
- The Q35 firmware loop initializes only the first 4096 GGTT entries. The suspect index is 0x40100, outside that loop. A later BLT command referenced 0x40100000. A numerically identical IOMMU fault address does not establish that it came from this translation. GPU virtual addresses and DMA addresses belong to different domains.

Next capture the entry before accelerator startup and compare it with the allocation descriptor when the mapping first appears. Check whether the stalled command uses that allocation. The stall also occurs during startup, so a connection to the failed GL readback remains unproven.

## Reproduce the user-space probes

Use a Mac with clang, lipo and an SDK supporting the x86-64 Mavericks deployment target. Supply a locally extracted Sierra root and its Mercury library. The output directory must be new and outside the checkout.

```sh
sh experimental/opengl/build.sh "$SIERRA_ROOT" "$OUT" "$MERCURY_DYLIB"
```

Transfer the directory intact to an isolated Mavericks test VM with the experimental kernel stack and IntelAccelerator already active. Snapshot first. GPU hangs are expected. From that directory run `sh run.sh`. The loader overrides apply to the probes only. The lock substitutes lack unfair-lock semantics and tracing and logging are discarded. Keep this tree out of system directories and WindowServer.

[all_gpu.c](all_gpu.c) enumerates renderers and tests a 64×64 buffer. [fbo_probe.c](fbo_probe.c) checks magenta and green in sequence, stopping at the first failure. The runner returns failure if either probe fails. A pass would still require independent checks of drawing and desktop compositing.
