"""Generate a separate diagnostic EFI from an existing Mavericks test profile."""
import hashlib,plistlib,sys,shutil,subprocess
from pathlib import Path
from profile_marker import build
base,donor,out,validator=map(Path,sys.argv[1:])
if out.exists():raise FileExistsError(out)
source=donor/'System/Library/Extensions'
ag='AppleGraphicsDeviceControl'
fb='AppleIntelKBLGraphicsFramebuffer'
shutil.copytree(base,out)
oc=out/'OC'
cfg=oc/'config.plist'
d=plistlib.loads(cfg.read_bytes())
for n,p,sub,exe in [(ag,source/'AppleGraphicsControl.kext/Contents/PlugIns','',''),(fb,source,'Contents/','MacOS/')]:
 name=n+'.kext'
 target=oc/'Kexts'/name
 shutil.copytree(p/name,target)
 binary=target/sub/exe/n
 raw=binary.read_bytes()
 if n==ag:
  if hashlib.sha256(raw).hexdigest()!='953739d2c8c3aa56c8bdf63422d0523ee02b8830a722b43719793d156c0ec689':raise ValueError(n)
 else:
  binary.write_bytes(build(raw))
 d['Kernel']['Add'].append(dict(Arch='x86_64',BundlePath=name,Comment='KBL link trial',Enabled=True,ExecutablePath=sub+exe+n,MinKernel='13.4.0',MaxKernel='13.4.0',PlistPath=sub+'Info.plist'))
d['DeviceProperties']['Add']['PciRoot(0x0)/Pci(0x2,0x0)']={'AAPL,ig-platform-id':bytes.fromhex('00001259')}
d['Kernel']['Force']=[]
for n in ('IOGraphicsFamily','IOAcceleratorFamily2'):
 d['Kernel']['Force'].append(dict(Arch='x86_64',BundlePath='System/Library/Extensions/'+n+'.kext',Comment='Mavericks installer',Enabled=True,ExecutablePath=n if n=='IOGraphicsFamily' else 'Contents/MacOS/'+n,Identifier='com.apple.iokit.'+n,MinKernel='13.4.0',MaxKernel='13.4.0',PlistPath='Info.plist' if n=='IOGraphicsFamily' else 'Contents/Info.plist'))
cfg.write_bytes(plistlib.dumps(d))
subprocess.run([validator,cfg],check=True)
