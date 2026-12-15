# Test 08 — Hardware OpenGL rendering on HD 630

Mavericks 13F34, Sierra 16G29 graphics components, 2 GiB Q35 guest, physical HD 630 over VFIO. The main display still reported Quartz acceleration off. All draws were offscreen, with process-local libraries and an accelerated CGL context with recovery disabled.

## Firmware comparison

The original EFI reserved 64 MiB but populated only 16 MiB of GGTT entries. The old value at GPU address 0x40100000 was visible even before Darwin. During initialization it changed to a shared page, then returned to 0x243b15b00f before any logged GPU reset. The first 2025-page span matches the size of one 1920×1080 RGBA8 surface. The polling trace had a gap during PCI initialization.

Sierra's framebuffer FBMemMgr_Init reads a GGTT entry at 0x2c677 and saves its masked address at controller offset 0x2fe0. FBMemMgr_GetRecycleInfo copies this field into the first range. The accelerator's IGStolenMemoryPool::prepareDescriptorList builds physical memory descriptors from ranges. This provides a plausible path for reusing an invalid address. Individual descriptor calls were not traced.

The [Q35 experiment](experimental/q35/) changed only the EFI driver in the boot tree. The opt-in build initialized and verified all 16384 pages of the existing reservation. The IOMMU remained enabled.

| Observation | 16 MiB window | 64 MiB window |
| --- | --- | --- |
| GGTT entry at GPU VA 0x40100000 | 0x243b15b00f | 0x7a50000f |
| GPU hang / restart messages | 1 / 1 | 0 / 0 |
| Clear/readback | Failed in Test 07 | Passed at 64×64 and 16×16 |

The new page falls inside the guest reservation [0x77f00000, 0x7bf00000). RCS head and tail advanced together. This is a single successful boot. Display offset warnings persisted.

## Shader test

Use the [Test 07 build and launch steps](TEST-07.md) with the opt-in EFI above. The updated runner also executes [triangle.c](triangle.c). The initial draw exposed a missing OSAtomicDecrement32 in Sierra CVMS. The process-local shim now provides increment and decrement. A shader indexing positions with gl_VertexID passed once and subsequently crashed in the glDrawArrays path. The exact cause is unknown.

The checked-in variant supplies positions through a vertex buffer. Each fresh process compiles GLSL 150 shaders and draws 32 alternating green and red triangles on blue. The CPU checks every RGBA8 pixel against the projected triangle at pixel centers. Ten processes passed in two groups of five, covering 320 frames and 1,310,720 pixels. The lab loaded the triangle and updated shim from a separate test volume alongside the Test 07 libraries. The consolidated builder packages them together.

This establishes accelerated offscreen drawing in these probes. It does not establish WindowServer acceleration, general app compatibility, stability across boots or a desktop frame rate.
