# Test 09 — A hardware-rendered Cocoa window on Mavericks

A second boot with the full reservation from [Test 08](TEST-08.md) completed without a logged GPU hang. WindowServer reported no matching display context and disabled OpenGL. The display probe queried each online display separately with double buffering, acceleration and no recovery.

| Display | Mavericks libraries | Process-local Sierra libraries | Quartz |
| --- | --- | --- | --- |
| Main, mask 0x4, 1920×1080 | No accelerated formats | KBL Graphics 2.1 legacy and 4.1 core | Off |
| Secondary, mask 0x1, 1920×1080 | No accelerated formats | No accelerated formats | Off |

Both displays reported origin (0,0). The main display mask already overlaps the Intel renderer mask 0x1c. Changing the primary display alone would not resolve the stock loader failure.

## Window test

The first legacy immediate-mode experiment returned the triangle color at frame zero and the background at frames 60, 120 and 180. The progress bar remained visible. The revised test uses a static vertex buffer and reads the center pixel before every swap. These changes were tested together, so the responsible change is unresolved.

Two 240-frame runs in a 640×360 NSWindow passed the center color threshold and GL error checks. Logged samples returned RGB (140,135,192). A guest screen capture showed the interpolated triangle and moving progress bar. During the second run, the physical display plane B's tiled scanout at (960,370) contained 0xff8c87c0, matching the sampled RGB. This checks scanout memory, not the monitor itself. Only the center was checked every frame. The loop sleeps 50 ms per frame and is unsuitable for FPS measurements.

## Reproduction

Build the [isolated tools](TEST-07.md) with the current builder. In the test guest, from the output directory, run `sh run.sh display` to compare both loaders, then `sh run.sh window` for the Cocoa test. The original lab used separate read-only probe volumes. The consolidated build produced identical probe executables.

The window used an accelerated legacy context in a single process. WindowServer ran separately as _windowserver with the stock libraries. Its launch configuration was left untouched. A future compositor experiment needs guest administrator access and a recoverable test system. Never point a privileged service at user-writable libraries or removable media.
