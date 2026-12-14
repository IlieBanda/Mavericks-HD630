"""Compare Mach-O x86-64 vtable slots on disk, before kext linking."""
from pathlib import Path
import struct,subprocess,re,sys

def read(p,c):
 def run(*cmd):return subprocess.check_output([*cmd,p],text=True)
 b=p.read_bytes()
 syms={}; rev={}
 for addr,name in re.findall(r'^([0-9a-f]{16}) . (\S+)',run('nm','-n'),re.M):
  rev[int(addr,16)]=name;syms[name]=int(addr,16)
 tag=str(len(c))+c
 start=syms['__ZTV'+tag]
 end=syms['__ZTVN'+tag+'9MetaClassE']
 segments=[(int(v,16),int(sz,16),int(f)) for v,sz,f in re.findall(r'vmaddr (0x\w+)\s+vmsize (0x\w+)\s+fileoff (\d+)',run('otool','-l'))]
 offset=next(f+start-v for v,sz,f in segments if v<=start<end<=v+sz)
 reloc={int(a,16):name for a,name in re.findall(r'^([0-9a-f]+) False .*?True\s+UNSIGND False\s+(\S+)',run('otool','-rv'),re.M)}
 entries=[]
 for i in range(16,end-start,8):
  ptr=struct.unpack_from('<Q',b,offset+i)[0]
  entries.append(reloc.get(start+i,rev.get(ptr,'?' if ptr else '-')))
 while entries and entries[-1]=='-':entries.pop()
 return entries

def find(root,name):
 return next(x for x in Path(root).rglob(name) if x.is_file())
if __name__=='__main__':
 m,s=sys.argv[1:]
 cols=[read(find(x,'IOGraphicsFamily'),'IOFramebuffer') for x in (m,s)]
 cols += [read(find(x,n),'AppleIntelFramebuffer') for x,n in [(m,'AppleIntelFramebufferAzul'),(s,'AppleIntelKBLGraphicsFramebuffer')]]
 print('offset\tMavericks\tSierra\tAzul\tKBL')
 for i in range(max(map(len,cols))):
  print(hex(16+i*8),*(l[i] if i<len(l) else '' for l in cols),sep='\t')
