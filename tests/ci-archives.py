"""Exercise the release packager and the exact offline validation step on Ubuntu."""
import hashlib
from pathlib import Path
import subprocess
import sys
import tarfile
import tempfile
import textwrap
import zipfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'tools'))
from ci_binary import package_binary

workflow = (ROOT/'.github/workflows/build.yml').read_text(encoding='utf-8')
check = workflow.split('Check all eight archives and generate SHA256SUMS',1)[1]
check = textwrap.dedent(check.split('run: |',1)[1].split('\n      - name:',1)[0])
assert 'sha256sum --check SHA256SUMS' in check
assert 'archive: false' in workflow and 'skip-decompress: true' in workflow
assert "matrix.os == 'windows' && 'zip' || 'tar.gz'" in workflow


def validate(directory, success):
    result = subprocess.run(['bash','-c',check], cwd=directory, text=True,
                            capture_output=True, timeout=30)
    assert (result.returncode == 0) == success, (result.stdout, result.stderr)


with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    dist = work/'dist'
    dist.mkdir()
    binary, notice = work/'sample', work/'notice'
    notice.write_bytes(b'musl fixture')
    expected = {}
    for system in ('linux','linux-musl','macos','windows'):
        for arch in ('amd64','arm64'):
            windows = system == 'windows'
            exe = 'ellinika-c.exe' if windows else 'ellinika-c'
            suffix = '.zip' if windows else '.tar.gz'
            binary.write_bytes(bytes(range(256)) + (system+'-'+arch).encode())
            members = [(binary,exe,0o755),(ROOT/'LICENSE','LICENSE',0o644)]
            if system == 'linux-musl':
                members.append((notice,'musl-COPYRIGHT',0o644))
            payload = {name:path.read_bytes() for path,name,_ in members}
            asset = package_binary(dist,system,arch,members)
            assert asset.name == f'ellinika-c-{system}-{arch}{suffix}'
            data = asset.read_bytes()
            assert package_binary(dist,system,arch,members).read_bytes() == data
            expected[asset.name] = hashlib.sha256(data).hexdigest()
            if windows:
                with zipfile.ZipFile(asset) as z:
                    assert z.namelist() == [exe,'LICENSE'] and z.testzip() is None
                    assert {name:z.read(name) for name in z.namelist()} == payload
            else:
                with tarfile.open(asset,'r:gz') as t:
                    assert t.getnames() == list(payload) and t.getmember(exe).mode == 0o755
                    assert {name:t.extractfile(name).read() for name in t.getnames()} == payload
    validate(dist,True)
    sums = (dist/'SHA256SUMS').read_text().splitlines()
    assert len(sums) == 8 and {line.split()[1]:line.split()[0] for line in sums} == expected
    for readme in ('README.md','README.el.md','GUIDE.md'):
        text = (ROOT/readme).read_text(encoding='utf-8')
        assert all(asset in text for asset in expected), readme
    target = dist/'ellinika-c-windows-arm64.zip'
    target.unlink()
    validate(dist,False)
    target.write_bytes((dist/'ellinika-c-macos-arm64.tar.gz').read_bytes())
    validate(dist,False)
    with zipfile.ZipFile(target,'w') as z:
        z.writestr('ellinika-c.exe',b'fixture')
        z.writestr('LICENSE',b'fixture')
        z.writestr('extra',b'unexpected')
    validate(dist,False)
    print('PASS  two Windows ZIPs, six tarballs, checksums and three invalid release sets')
