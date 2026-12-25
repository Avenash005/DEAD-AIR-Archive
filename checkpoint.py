"""Save the sanitized source snapshot using exactly the paths in the baseline."""
from phase0 import ROOT,LAB,OUT,inventory,checked_engine_ini
import hashlib,json,zipfile
from pathlib import PurePosixPath

def checkpoint():
    inventory()
    target=ROOT/'Checkpoints'/'Main01-local.zip'
    target.parent.mkdir(exist_ok=True)
    entries=json.loads((OUT/'baseline.json').read_text())
    expected={}
    for path,(_,digest) in entries.items():
        file=LAB/path
        if not file.resolve().is_relative_to(LAB) or '..' in PurePosixPath(path).parts or ':' in path:
            raise ValueError('Unexpected path')
        data=file.read_bytes()
        if path=='Config/DefaultEngine.ini':
            data=checked_engine_ini()
            digest=hashlib.sha256(data).hexdigest()
        if hashlib.sha256(data).hexdigest()!=digest:
            raise ValueError('Lab changed at '+path)
        expected[path]=digest
    if not target.exists():
        with zipfile.ZipFile(target,'x',zipfile.ZIP_DEFLATED,compresslevel=2) as z:
            for path in expected:
                if path=='Config/DefaultEngine.ini':
                    z.writestr(path,checked_engine_ini())
                else:
                    z.write(LAB/path,path)
    with zipfile.ZipFile(target) as z:
        if len(z.namelist())!=len(expected) or set(z.namelist())!=set(expected):
            raise ValueError('Unexpected entries')
        for path,digest in expected.items():
            if hashlib.sha256(z.read(path)).hexdigest()!=digest:
                raise ValueError('Archive mismatch at '+path)
    print(len(expected),'verified entries, bytes',target.stat().st_size)
    print('Archive SHA256',hashlib.file_digest(target.open('rb'),'sha256').hexdigest())

if __name__=='__main__':
    checkpoint()
