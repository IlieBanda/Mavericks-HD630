"""Locate sampled virtual RIPs by matching a contiguous QEMU x/32bx dump."""
from pathlib import Path
import re
import sys

def locate(trace, binary):
    data = bytearray()
    base = None
    for line in trace.splitlines():
        row = re.fullmatch(r'\s*([0-9a-fA-F]+):((?:\s+0x[0-9a-fA-F]{2})+)\s*', line)
        if not row:
            continue
        addr = int(row[1], 16)
        if base is None:
            base = addr
        if addr != base + len(data):
            raise ValueError("Expected one contiguous dump")
        data.extend(int(x, 16) for x in row[2].split())
    pos = binary.find(data)
    if len(data) < 32 or pos < 0 or binary.find(data, pos+1) >= 0:
        raise ValueError("Need at least 32 bytes with exactly one match")
    offsets = {pos + ip - base for ip in map(lambda s: int(s,16),
               re.findall(r'\bRIP=([0-9a-fA-F]+)', trace)) if base <= ip < base+len(data)}
    if not offsets:
        raise ValueError("No RIP inside the dump")
    return len(data), pos, sorted(offsets)

if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("Usage: python3 locate_sample.py trace.txt framebuffer-binary")
    size, start, hits = locate(Path(sys.argv[1]).read_text(), Path(sys.argv[2]).read_bytes())
    print(size, "bytes at", hex(start), "RIP file offsets", *map(hex, hits))
