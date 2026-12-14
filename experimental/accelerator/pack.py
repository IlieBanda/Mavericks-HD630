from pathlib import Path as P
import plistlib as pl,sys,subprocess as sp
work,s=map(P,sys.argv[1:])
d=work/'lab'
d.mkdir()
seen=set()
cid='org.mavlab.Compat'
rename={'__os_log_default':'_ma_log','__os_log_internal':'_ma_emit','_gpu_describe':'_ma_desc','_gpu_accumulate_time':'_ma_time','__ZN12IOUserClient21copyClientEntitlementEP4taskPKc':'_ma_ent','__ZN11OSSerialize18binaryWithCapacityEjPvS0_':'_ma_ser'}
for n in ('Compat','IOAcceleratorFamily2','AppleIntelKBLGraphics'):
 c=d/(n+'.kext')/'Contents'
 (c/'MacOS').mkdir(parents=True,exist_ok=True)
 b=(work/n).read_bytes()
 if n=='Compat':
  info=dict(CFBundleName=n,CFBundleIdentifier=cid,CFBundleExecutable=n,CFBundlePackageType='KEXT',CFBundleVersion='1.0.0',OSBundleCompatibleVersion='1.0.0',OSBundleRequired='Root',OSBundleLibraries={'com.apple.kpi.libkern':'12.0.0'})
 else:
  info=pl.loads((s/(n+'.kext')/'Contents/Info.plist').read_bytes())
  info['OSBundleLibraries'][cid]='1.0.0'
  for old,new in rename.items():
   if old.encode()+b'\0' in b:
    if b.count(old.encode()+b'\0')!=1: raise ValueError(old)
    seen.add(old)
    b=b.replace(old.encode()+b'\0',new.encode().ljust(len(old)+1,b'\0'))
 (c/'Info.plist').write_bytes(pl.dumps(info))
 (c/'MacOS'/n).write_bytes(b)
 print(n,info['CFBundleVersion'])

if seen!=set(rename): raise ValueError('Missing expected imports')
def symbols(name,flag):
 return set(sp.check_output(['nm',flag,d/(name+'.kext')/'Contents/MacOS'/name],text=True).splitlines())
if not set(rename.values())<=symbols('Compat','-gjU'): raise ValueError('Missing exports')
for name in ('IOAcceleratorFamily2','AppleIntelKBLGraphics'):
 if set(rename)&symbols(name,'-uj'): raise ValueError('Old import remained')
