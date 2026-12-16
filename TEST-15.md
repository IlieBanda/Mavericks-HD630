# Test 15 — Web content and accelerator panic

Added QEMU user networking via USB CDC ECM in the Q35 guest. Mavericks loaded AppleUSBCDCECMData and obtained a DHCP lease. A guest HTTP request to example.com returned 200. Safari received the page title but drew a white page with a large yellow rectangle. The rectangle disappeared with the hidden window and reappeared at another location on the new page. This observation does not identify which layer produced the bad pixels.

Later the VM halted in the WindowServer thread with a kernel page fault. IOAcceleratorFamily2 311.14 offset 0x18e86 falls inside IOAccelResource2::prepare(). The faulting instruction tested a byte at RSI + 12 with RSI zero, immediately after loading the pointer from R15 + 0x70. AppleIntelKBLGraphics 10.2.5 was also on the stack. The missing resource field needs investigation before changing resource lifetime or accounting. No causal link to networking or the previous user-space fix has been established.

After a cold guest start, en1 came up automatically and outbound connections resumed. Safari restored its window with similar artifacts. The same panic offset recurred while reconfiguring USB devices, again in WindowServer. Avoid treating the USB change as proof of the cause.
