# Test 13 — Display mirroring and cold boot

Mavericks 13F34, HD 630 via PCI passthrough, two vCPUs and 2 GiB RAM. The physical output ran at 1920×1080. The virtual display lacked Quartz acceleration.

## Windowed OpenGL

The lab Sierra OpenGL environment ran [speed_probe.m](speed_probe.m) with swap interval 1. Each run draws into a 1280×720 window for about ten seconds. These are application swaps per second.

| Layout | Refresh | Swaps/s |
| --- | --- | --- |
| Mirrored | 239.86 Hz | 78.56, 78.34 |
| Extended, immediately after splitting | 60 Hz | 59.98 |
| Extended, physical main, virtual right | 239.86 Hz | 237.49, 237.36, 238.33 |

A host sampler also watched the frame marker in the active display plane. It saw 391 changes in five seconds while mirrored. In four seconds of extended mode it sampled 876 of roughly 959 refresh slots. All 875 consecutive sample pairs differed. Missing slots remain unknown. This measures display memory, not panel response or arbitrary app performance.

## Cold boot

A rebuilt prelinked kernel introduced Mavericks graphics control modules absent from the earlier working cache. Boot faulted in OSMetaClass::postModLoad. Excluding AppleGraphicsDeviceControl alone still reproduced the fault. The following OpenCore Kernel Block exclusions together reached userspace on the same guest disk (x86_64, Darwin 13.4.0 only, Strategy Exclude).

- com.apple.driver.AppleGraphicsDevicePolicy
- com.apple.driver.AppleGraphicsControl
- com.apple.iokit.IOAcceleratorFamily2
- com.apple.AppleGraphicsDeviceControl

The lab injects the replacement accelerator family and graphics device control from Sierra. This result does not isolate a single culprit.

Mavericks later tried to load its on-disk AppleGraphicsDevicePolicy and reported a vtable link failure. The system reached the desktop on virtual VGA. The physical monitor was off, so this boot did not verify physical output.

## Display helper

Build the two lab tools on a Mac with a compatible SDK.

```sh
xcrun clang -target x86_64-apple-macos10.9 layout13.c -framework CoreGraphics -framework CoreFoundation -framework IOKit -o layout
xcrun clang -target x86_64-apple-macos10.9 speed_probe.m -framework Cocoa -framework OpenGL -o speed
```

Run `./layout` to inspect the displays. This lab expects accelerated mask 4 and unaccelerated mask 1. With both detected, `./layout split 240` disables mirroring, places virtual VGA to the right, and requests 1080p for the session. Use only with a compatible monitor. `./layout login` waits for the pair, sleeps and wakes the displays once, then requests the same layout. The waiting process was started in Aqua. Hot-plug detection and automatic wake remain unverified. It exits after configuration and does not monitor subsequent disconnects.

## Late monitor power-on and application launch

With VM 109 already at the desktop, a monitor powered on late appeared in the waiting helper. Its log recorded mirrored 240 Hz, display sleep and wake, extended 60 Hz with virtual VGA primary, then the HD 630 primary at 1920×1080 240 Hz with Quartz enabled. The physical counter advanced 240 times in one second. The user confirmed the desktop. This is one successful late connection, not a cold boot guarantee.

Build the [application picker and renderer check](experimental/opengl/apps.sh) with `sh experimental/opengl/apps.sh /absolute/new/folder`. The picker expects the isolated Test 12 files in /Library/KBLWindowTest/gl. Open HD630-launch, then select HD630-verify. On 13F34 this returned KBL Graphics with an accelerated NSOpenGLContext and no fallback. The launch environment applies to the selected application and may propagate to its children. Only try closed, trusted 64-bit apps with saved work. Regular Finder launches are unchanged. Other applications and shader paths remain unverified.
