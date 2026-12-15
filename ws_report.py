"""Summarize local Mavericks WindowServer crash reports without printing raw logs."""
import argparse
from collections import Counter
from pathlib import Path
import re


def signature(report):
    fault = re.search(r'^Exception Codes:\s+(\w+) at (0x[0-9a-fA-F]+)', report, re.M)
    thread = re.search(r'^Thread \d+ Crashed:.*?\n(.*?)(?:\n\s*\n|\Z)', report, re.M | re.S)
    if not thread or not fault:
        return 'unclassified'
    frame = re.search(r'^\d+\s+GLEngine\s+0x[\da-fA-F]+\s+(\w+) \+ (\d+)', thread[1], re.M)
    if not frame:
        return 'no GLEngine frame'
    return f'{fault[1]} at {int(fault[2],16):#x}, {frame[1]} + {frame[2]}'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory', type=Path)
    args = parser.parse_args()
    counts = Counter(signature(p.read_text(errors='replace'))
                     for p in args.directory.glob('WindowServer*.crash'))
    if not counts:
        parser.error('No WindowServer crash reports found')
    for key, count in counts.most_common():
        print(count, key)


if __name__ == '__main__':
    main()
