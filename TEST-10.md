# Test 10 — WindowServer obtained a display context, then crashed

Mavericks 13F34, HD 630 via VFIO, full reservation from [Test 08](TEST-08.md). This was a disposable, snapshotted guest. The experiment is unsuitable for normal login.

## Compositor load

The original service reported no matching OpenGL context. A temporary service definition pointed WindowServer alone at a root-owned copy of the Sierra components used in [Test 09](TEST-09.md). The stock plist and system frameworks were left intact. The loader log confirmed the local GLEngine and supporting libraries. WindowServer logged both an unsuitable device and acquisition of a display context followed by enabling OpenGL. The log does not identify a physical connector. A working desktop could not be sustained.

## Repeated failure

All 14 archived WindowServer reports in the first sample showed KERN_INVALID_ADDRESS at 0x450 with glDrawRangeElements_IMM_Exec + 1168 as the first named GLEngine frame. A representative QuartzCore call chain went through CA::OGL::GLContext::draw_elements, array_flush and tiled image drawing. The immediate faulting frame was unsymbolicated. This differs from the earlier render queue stall.

Run `python3 ws_report.py DIRECTORY` on local Mavericks text crash reports. The utility reports signatures without printing the raw logs. The repeated offset alone cannot identify the invalid object.

The first supervisor ran again after restoring the service. An apparently normal login screen was not evidence of rollback. The guest did not respond to an ACPI shutdown request, so the lab VM was stopped and restored from its pre-test snapshot. The second supervisor explicitly disabled repeat launches and watched for a PID change.

## Primary display identification and second run

The second run paired the page-flip setup and OpenGL context acquisition messages by device pointer within one WindowServer process. The associated display ID matched the main Intel display from Test 09. The log therefore ties OpenGL activation to the HD 630. This is stronger evidence than observing menu transparency. No independent Quartz status query completed during that interval.

An experimental library intended to stage client indices in an element buffer was loaded, but its first-call marker was absent. There is no evidence that the indexed draw actually took the alternative path. The process disappeared from the supervisor's checks and loginwindow aborted. No matching WindowServer crash report was available for that run. A new stock WindowServer then reported no matching OpenGL context again.

Next isolate the failing draw in an unprivileged application. Compare client-side vertex and index arrays with buffer-backed equivalents using identical draw calls, state and synchronization. Confirm which entry point runs before testing any change to the compositor again. No service modifications or binary libraries are distributed here.
