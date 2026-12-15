# Test 12 — Accelerated desktop from a powered-off guest

Mavericks 13F34, HD 630 via VFIO, Q35 with the 32 MiB configuration from [Test 11](TEST-11.md). The host remained on Linux throughout. This was a cold guest start, not a bare-metal boot.

## What changed

The test guest retained a root-owned copy of the isolated Sierra components and the original WindowServer job definition. Only the guest WindowServer job received the library overrides and GLLLVM_NO_JIT=1 at startup. Other system frameworks remained untouched. After normal guest shutdown the next boot used no probe USB volume and no running-session service swap. Keep a recoverable offline snapshot. A broken compositor can prevent login.

## Checks

- A separate display probe using stock libraries reported Quartz enabled on the main 1920×1080 display and off on virtual VGA. That client still had no accelerated pixel formats. With the local Sierra stack the same probe obtained KBL Graphics 2.1 and 4.1.
- The window probe reported Quartz enabled and zero failed center samples in 240 frames. Two different plane B surface bases contained the expected center and background colors while the window was visible.
- The hardware frame counter advanced 120 counts in approximately two seconds and 180 in approximately three seconds, consistent with a 60 Hz signal. See the [i915 pipe counter definitions](https://raw.githubusercontent.com/torvalds/linux/v6.12/drivers/gpu/drm/i915/i915_reg.h). This measures refresh, not unique application frames. The color probe deliberately sleeps between draws.
- The live session used physical USB input. No GPU hang was logged during initial verification. The previous service unload timeout has not been shown to be fixed. This test avoids that transition.

An offline candidate image was prepared from the powered-off guest using an independent Lenovo EFI. The partition table, FAT filesystem and guest system version were checked. It has not been booted natively. No guest images or machine identities are distributed here.

## Physical monitor follow-up

The monitor was initially black with its backlight on even though the virtual display, hardware refresh counter and sampled plane pixels looked correct. Changing the mode to 720p and back alone did not recover the picture. After a display-only sleep (`pmset displaysleepnow`) followed by keyboard wake, the user confirmed a visible desktop. The sequence changed the two displays from mirrored to extended. This observation does not isolate a cause.

Initially the virtual adapter became primary with Quartz off. The physical screen still reported Quartz on. A session-only display origin change moved the accelerated screen to (0,0) and placed virtual VGA to its right. A fresh query confirmed main=1, Quartz=1 and 1920×1080 for the physical screen. The offline image predates these session changes.
