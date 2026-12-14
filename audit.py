"""python3 audit.py <Mavericks extraction root> <Sierra extraction root>"""
from pathlib import Path as P
import subprocess as sp,sys,re,hashlib
M,S=map(P,sys.argv[1:])
def run(*a):return sp.check_output(a,text=True)
def symbols(p,flag='-gjU'):return set(run('nm','-arch','x86_64',flag,p).splitlines())
def get(root,n):return next(p for p in root.rglob(n) if p.is_file())
F=get(S,'AppleIntelKBLGraphicsFramebuffer')
D=get(S,'AppleGraphicsDeviceControl')
B=P(__file__).with_name('bridge.o')
K=get(M,'mach_kernel')
for p,h in [(F,'8be947b6386745d0aafeee9f46e46f56b7b80577203a006626c9a7d51e23d8d4'),(D,'953739d2c8c3aa56c8bdf63422d0523ee02b8830a722b43719793d156c0ec689')]:
 if hashlib.sha256(p.read_bytes()).hexdigest()!=h:raise ValueError('Different donor: '+str(p))
def slots(p):
 tables=[(int(a,16),n) for a,n in re.findall(r'^([0-9a-f]+) . (__ZTV\S+)',run('nm','-n',p),re.M)]
 for a,s in re.findall(r'^([0-9a-f]+).*? (__ZN(?:9IOService|15IORegistryEntry)4init\S+)',run('otool','-rv',p),re.M):
  addr=int(a,16);v,n=max(t for t in tables if t[0]<=addr)
  yield (addr-v,'dictionary' if 'Dictionary' in s else 'plane',n,s)
refs=set()
for p in (get(M,'AppleIntelFramebufferAzul'),get(M,'AppleGraphicsDeviceControl'),F,D):
 rows=list(slots(p))
 if not rows:raise ValueError('No slots for '+str(p))
 for off,kind,name,sym in rows:
  print(p.name,hex(off),kind,name)
  if p in (F,D):
   if (off,kind) not in refs or sym not in symbols(B):raise ValueError(sym)
  else:refs.add((off,kind))
kernel=symbols(K)
pool=kernel.copy()
for n in 'IOAcceleratorFamily2 IOGraphicsFamily IOSurface IOReportFamily IOACPIFamily IOPCIFamily'.split():pool.update(symbols(get(M,n)))
# Mavericks XNU 2422.115.4 config/IOKit.exports
for prefix,lock in [('IO','mtx'),('IOSimple','spin')]:
 for suffix,action in [('Lock','lock'),('Unlock','unlock'),('TryLock','try_lock')]:
  if '_lck_'+lock+'_'+action in kernel:
   pool.add('_'+prefix+'Lock'+suffix)
missing=(symbols(F,'-uj')|symbols(D,'-uj'))-(pool|symbols(D))
print('Before',sorted(missing))
after=(missing-symbols(B))|(symbols(B,'-uj')-kernel)
print('After (names only)',sorted(after))
if len(missing)!=3 or after:raise RuntimeError('Unexpected import set')
