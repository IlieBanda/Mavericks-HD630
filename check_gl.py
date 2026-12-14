import re,subprocess as sp,sys
from pathlib import Path
out,mercury=map(Path,sys.argv[1:])
def cmd(*args):return sp.check_output(args,text=True)
def exports(p):return set(cmd('nm','-arch','x86_64','-gjU',p).splitlines())
driver=out/'GL-test'
adapter=out/'HD630Mercury.dylib'
imports=set(re.findall(r'(\S+) \(from HD630Mercury\)',cmd('nm','-um',driver)))
print('GL imports from adapter:',len(imports))
old=exports(mercury)
print('Not in Mavericks:',imports-old)
print('Unmatched after re-export:',imports-old-exports(adapter))
if len(imports)!=45 or imports-old!={'_gpusGenerateCrashLog'} or imports-old-exports(adapter):
 raise SystemExit('Unexpected GL bindings')
if not re.search(r'LC_REEXPORT_DYLIB\s+cmdsize \d+\s+name /System/Library/PrivateFrameworks/GPUSupport.framework/Versions/A/Libraries/libGPUSupportMercury.dylib ',cmd('otool','-l',adapter)):
 raise SystemExit('Missing Mercury re-export')
