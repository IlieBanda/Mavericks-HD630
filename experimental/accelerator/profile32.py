"""Create a separate Sierra KBL framebuffer copy for the 32 MiB VM test."""
import argparse
from pathlib import Path
import shutil

def build(source, target):
    relative = Path("Contents/MacOS/AppleIntelKBLGraphicsFramebuffer")
    if target.exists() or target.resolve().is_relative_to(source.resolve()):
        raise ValueError("Choose a new directory outside the source bundle")
    data = (source / relative).read_bytes()
    marker = bytes.fromhex("00001259 00000000 5e900800 00000000 00030303 00006002 00000000 00000060")
    if data.count(marker) != 1:
        raise ValueError("Expected one matching Sierra 16G29 platform record")
    offset = data.index(marker) + 20
    updated = data[:offset] + (30 << 20).to_bytes(4, "little") + data[offset+4:]
    shutil.copytree(source, target)
    (target / relative).write_bytes(updated)
    print(f"Changed the 38 MiB field to 30 MiB at {offset:#x} in the copy")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("target", type=Path)
    args = parser.parse_args()
    build(args.source, args.target)
