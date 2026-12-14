"""Offline Sierra 16G29 link experiment only. Modifies signature-covered bytes."""
import hashlib, subprocess, sys, tempfile
from pathlib import Path

known = {
    'd76a1f93128e17c7059894a03cfac45512828161b896a4de15f461123cd23518': ['Wakeup'],
    '7924fc515f1a9de9538e823f72b164e658ed4f98804da42586b6b9b0742a780c': ['Sleep','Wakeup'],
}

def inventory(path):
    def run(*cmd):
        return subprocess.check_output([*cmd, str(path)])
    return sorted(run('nm','-uj').splitlines()), run('otool','-rv').splitlines()[1:]

def build(src, dst):
    data = src.read_bytes()
    kinds = known[hashlib.sha256(data).hexdigest()]
    imports, relocs = inventory(src)
    for kind in kinds:
        new = ('_IOLock'+kind).encode()
        old = new+b'_darwin14'
        if data.count(old+b'\0') != 1 or imports.count(old)!=1 or new in imports:
            raise ValueError('Unexpected symbol layout')
        data = data.replace(old+b'\0',new.ljust(len(old)+1,b'\0'))
        imports = sorted(new if x==old else x for x in imports)
        print(kind, sum(old in line for line in relocs), 'relocations')
        relocs = [line.replace(old,new) for line in relocs]
    with tempfile.TemporaryDirectory() as tmp:
        test = Path(tmp)/src.name
        test.write_bytes(data)
        if inventory(test) != (imports,relocs):
            raise ValueError('Unexpected relocation or import changes')
    with dst.open('xb') as f:
        f.write(data)

if __name__ == '__main__':
    build(*map(Path,sys.argv[1:]))
