"""Static symbol inventory. Does not emulate kxld, dependency versions or KPI visibility."""
from pathlib import Path
import subprocess,sys

def names(p,flags='-gjU'):
    return set(subprocess.check_output(['nm','-arch','x86_64',flags,p],text=True).splitlines())

def main(base,accel,kbl):
    providers = 'IOGraphicsFamily IOSurface AppleGraphicsDeviceControl IOReportFamily IOACPIFamily IOPCIFamily'.split()
    kernel = names(base/'mach_kernel')
    exported = set(kernel)
    for n in providers:
        exported.update(names(next(p for p in base.rglob(n) if p.is_file())))
    for f in base.parent.glob('IOKit*.exports'):
        for line in f.read_text().splitlines():
            a,sep,b = line.strip().partition(':')
            if sep and b in kernel:
                exported.add(a)
    for p in (accel,kbl):
        missing = names(p,'-uj')-exported
        print(p.name,len(missing))
        print(*sorted(missing),sep='\n')
        exported.update(names(p))

if __name__=='__main__':
    main(*map(Path,sys.argv[1:]))
