"""Look up compilers from outside the installation and source directories."""
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

binary = Path(sys.argv[1]).resolve()
suffix = '.exe' if os.name == 'nt' else ''
env = {k:v for k,v in os.environ.items() if k not in ('CC','CXX')}


def invoke(*args, fail=False, **variables):
    result = subprocess.run([executable, *args], cwd=project, env={**env, **variables},
                            encoding='utf-8', capture_output=True, timeout=60)
    if bool(result.returncode) != fail:
        raise AssertionError((args, result.returncode, result.stdout, result.stderr))
    return result.stdout + result.stderr


with tempfile.TemporaryDirectory(prefix='ellinika compiler ') as tmp:
    install, project, other = (Path(tmp)/name for name in ('bin','έργο','other'))
    for folder in (install, project, other):
        folder.mkdir()
    executable = install/binary.name
    shutil.copy2(binary, executable)
    c = project/'main.c'
    cpp = project/'main.cpp'
    c.write_text('#include <stdio.h>\nint main(void){ puts("42"); }\n', encoding='utf-8')
    cpp.write_text('#include <iostream>\nint main(){std::cout << 42;}\n', encoding='utf-8')
    for folder in (install, other):
        for name in ('gcc','g++'):
            f = folder/(name+suffix)
            if os.name != 'nt' and shutil.which(name):
                f.symlink_to(shutil.which(name))
            else:
                # The discovery-only checks below never execute this file.
                f.touch(mode=0o755)
    local_c = install/('gcc'+suffix)
    local_cpp = install/('g++'+suffix)
    report = invoke('doctor', PATH=str(other))
    for f in (local_c, local_cpp):
        assert str(install.resolve()/f.name) in report.replace('/',os.sep), report
    override = invoke('doctor', CC=str(other/local_c.name), CXX=str(other/local_cpp.name))
    assert str(other/local_c.name) in override and str(other/local_cpp.name) in override
    for src,var in ((c,'CC'),(cpp,'CXX')):
        message = invoke('compile',src,fail=True,**{var:'missing-compiler-171'})
        assert var+'=missing-compiler-171' in message
    if os.name != 'nt':
        for src,driver in ((c,'gcc'),(cpp,'g++')):
            if not shutil.which(driver):
                continue
            greek = project/('greek'+src.suffix)
            invoke('translate',src,'--short','-o',greek)
            exe = project/'program'
            invocation = invoke('compile',greek,'-o',exe)
            assert str(install.resolve()/driver) in invocation, invocation
            assert subprocess.check_output([exe], cwd=project, timeout=10).strip()==b'42'
        link = other/'ec'
        link.symlink_to(executable)
        executable = link
        assert str(install.resolve()/'gcc') in invoke('doctor')
        executable = install/binary.name
    local_c.unlink()
    local_cpp.unlink()
    # PATH-only resolution and compiler-free translation.
    report = invoke('doctor', PATH=str(other))
    for name in ('gcc','g++'):
        assert str(other/(name+suffix)) in report.replace('/',os.sep), report
    assert 'ακέραιος κύρια' in invoke('translate',c,PATH=str(project))
    if os.name != 'nt':
        (project/'gcc').symlink_to(other/'gcc')
        (project/'g++').symlink_to(other/'g++')
        report = invoke('doctor',PATH=str(install),fail=True)
        assert 'MISSING' in report and 'unavailable' in report
print('PASS  compiler precedence, explicit failures, companion discovery and PATH')
