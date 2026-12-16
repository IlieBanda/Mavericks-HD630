# Test 14 — WindowServer exit during IOSurface texture binding

Four WindowServer crashes on Mavericks 13F34 identified the same unresolved symbol, IOSurfaceAllowsPixelSizeCasting, from the isolated Sierra 16G29 GLEngine. Three occurred within 25 seconds. The latest stack went through QuartzCore attach_surface_texture and the dynamic loader. The serial log showed no GPU restart signature.

The Sierra routine reads a per-surface permission. Mavericks lacks this export. The process-local compatibility library now declines casting so GLEngine retains its element-size check. It makes no assumptions about Mavericks private structure offsets. The older library was saved before replacement. The new export covers the last missing IOSurface import in this GLEngine against the tested Mavericks framework.

Build the [probe](experimental/opengl/surface.c) with the same compiler target as the OpenGL suite.

```sh
xcrun clang -target x86_64-apple-macos10.9 experimental/opengl/surface.c -framework OpenGL -framework IOSurface -framework CoreFoundation -o surface
```

With the updated compatibility library and Test 11 process environment, KBL Graphics completed 50 successive IOSurface texture bindings without a reported CGL or GL error. This checks binding, not pixel correctness or support for reinterpretation across element sizes.

After logout the login UI rendered black despite an active SecurityAgent. After login, one WindowServer survived the layout change and opening and closing Calculator. The primary panel reported Quartz on, 1080p 240 Hz, mirroring off. The hardware refresh counter corroborated the rate. This short run does not establish application FPS or long-term stability. The virtual display remains unaccelerated.
