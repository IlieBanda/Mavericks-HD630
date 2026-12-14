"""Build an offline x86_64 link-test copy. This changes the signed Mach-O."""
from pathlib import Path
import hashlib,struct as st,sys

def build(raw):
    if hashlib.sha256(raw).hexdigest()!='8be947b6386745d0aafeee9f46e46f56b7b80577203a006626c9a7d51e23d8d4':
        raise ValueError('Expected the original Sierra 16G29 KBL framebuffer')
    b=bytearray(raw)
    def read(o,fmt='I'):return st.unpack_from('<'+fmt,b,o)
    def write(o,fmt,*args):st.pack_into('<'+fmt,b,o,*args)
    off=32
    sections=[]
    for _ in range(read(16)[0]):
        cmd,size=read(off,'II')
        if cmd==2: sym,n,strings,_=read(off+8,'4I')
        if cmd==11: dyn=off
        if cmd==25:
            for j in range(read(off+64)[0]):
                section=off+72+80*j
                sections.append(section)
                if b[section:section+6]==b'__bss\0':
                    idx=len(sections)
                    addr,length=read(section+32,'QQ')
                    end=addr+length
                    vm,sizevm=read(off+24,'QQ')
                    if end+4>vm+sizevm:raise ValueError('No space')
                    write(section+40,'Q',length+4)
        off+=size
    if idx!=len(sections) or end!=0x1ce680:raise ValueError('Unexpected BSS layout')
    defined,first,count=read(dyn+20,'3I')
    rel,num=read(dyn+64,'2I')
    names=[strings+read(sym+i*16)[0] for i in range(n)]
    target,=[i for i in range(first,first+count) if b.startswith(b'___llvm_profile_runtime\0',names[i])]
    # Move the former import to the end of the defined external range.
    pivot=sym+16*first
    orig=sym+16*target
    b[pivot+16:orig+16]=b[pivot:orig]
    write(pivot,'IBBHQ',names[target]-strings,0xf,idx,0,end)
    write(dyn+20,'3I',defined+1,first+1,count-1)
    hits=[]
    for off in range(rel,rel+8*num,8):
        address,info=read(off,'II')
        if not info & (1<<27):raise ValueError('Expected external relocation')
        i=info&0xffffff
        if i==target:hits.append(address)
        new=first if i==target else i+1 if first<=i<target else i
        write(off+4,'I',(info&0xff000000)|new)
    if hits!=[0x8b098]:raise ValueError('Unrecognized profiling references')
    return bytes(b)

if __name__=='__main__':
    result=build(Path(sys.argv[1]).read_bytes())
    with Path(sys.argv[2]).open('xb') as f:f.write(result)
    print(hashlib.sha256(result).hexdigest())
