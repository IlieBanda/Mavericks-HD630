"""Summarize RCS ring snapshots from a Mavericks Intel serial log, offline."""
import re
import sys
from pathlib import Path

def reports(text):
    for block in text.split("Intel GPU Hang Summary")[1:]:
        def num(key):
            m = re.search(key+r'\s*=\s*(0x[0-9a-fA-F]+)', block)
            return int(m[1],16) if m else None
        context = re.search(r'Processing hang for hardware context ID\[(\d+)\]', block)
        if not context or '-- RCS Ring --' not in block:
            continue
        head,tail,start = map(num,("RING_HEAD","RING_TAIL","RING_START"))
        if None in (head,tail,start):
            continue
        # The same offsets can recur in BCS. Only use the first RCS dump.
        lines = re.findall(r'^\s*(0x[\da-fA-F]{8})\s*:\s*(0x[\da-fA-F]{8})',block,re.M)
        words={}
        for off,val in lines:
            off=int(off,16)
            if off in words:break
            words[off]=int(val,16)
        cmd=[words.get((head&0x1ffffc)+i*4) for i in range(6)]
        result=dict(context=int(context[1]),head=hex(head),tail=hex(tail),start=hex(start),
                    ipehr=hex(num('IPEHR')) if num('IPEHR') is not None else None)
        if cmd[0]==0x7a000004 and None not in cmd:
            _,flags,lo,hi,data,upper=cmd
            result.update(command='PIPE_CONTROL',flags=hex(flags),
                          space='GGTT' if flags&(1<<24) else 'PPGTT',
                          cs_stall=bool(flags&(1<<20)),post_sync=(flags>>14)&3,
                          target=hex((hi<<32)|(lo&~7)),value=hex((upper<<32)|data))
        yield result

if __name__=='__main__':
    import json
    for name in sys.argv[1:]:
        for record in reports(Path(name).read_text(errors='replace')):
            print(json.dumps(record))
