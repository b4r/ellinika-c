"""Exercise the actual Make recipes and Git hook events in a throwaway checkout."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def verify(repo):
    env = {k:v for k,v in os.environ.items()
           if not k.startswith(('GIT_', 'MAKE')) and k not in ('MFLAGS', 'VERSION', 'TAG')}
    env.update(GIT_CONFIG_NOSYSTEM='1', GIT_CONFIG_GLOBAL=os.devnull, HOME=str(repo.parent),
               GIT_TERMINAL_PROMPT='0', LC_ALL='C.UTF-8')

    def run(*cmd, fail=False, **extra):
        r = subprocess.run(cmd, cwd=repo, env=dict(env, **extra), capture_output=True,
                           encoding='utf-8', timeout=30)
        assert bool(r.returncode) == fail, (cmd, r.stdout, r.stderr)
        return r.stdout + r.stderr

    def git(*args):
        return run('git', *args)

    def make(*args, **kwargs):
        # Log recursive resource generation. The full build checks the outputs separately.
        return run('make', '-s', '--no-print-directory', 'MAKE=echo', *args, **kwargs)

    repo.mkdir()
    (repo/'docs').mkdir()
    (repo/'tools').mkdir()
    for path in ('Makefile','tools/release.py','tools/project_version.py','tools/make-help.txt'):
        shutil.copyfile(ROOT/path, repo/path)
    shutil.copytree(ROOT/'tools/hooks', repo/'tools/hooks')
    catalog = repo/'docs/catalog.json'
    initial = b'{ "project": {"version" : "1.1.0"}, "other": "1.1.0" }\r\n'
    catalog.write_bytes(initial)
    git('init', '-q')
    git('config', 'user.name', 'Local test')
    git('config', 'user.email', 'test@example.invalid')
    git('add', '.')
    git('commit', '-qm', 'Initial')
    assert make('version').strip() == '1.1.0'
    assert 'make install-hooks' in make('help')
    for args in [('bump',), ('version', 'bump'), ('version-bump',)]:
        result = make(*args, VERSION='9.9.9')
        assert all(v in result for v in ['1.1.1','1.2.0','2.0.0','Preview only'])
    make('bump-minor', 'bump-major', fail=True)
    make('bump-patch', 'test', fail=True)
    make('bump-patch', 'VERSION=2.0.0', fail=True)
    for value in ('0.2.0','1.1.0','v2.0.0','1.1.0-rc.3','1.1.01','2.0.0; touch bad'):
        make('bump', 'VERSION='+value, fail=True)
    assert catalog.read_bytes() == initial and not (repo/'bad').exists()
    for part, result in [('major','2.0.0'),('minor','1.2.0'),('patch','1.1.1')]:
        assert 'resources' in make('bump-'+part)
        assert catalog.read_bytes() == initial.replace(b'1.1.0',result.encode(),1)
        catalog.write_bytes(initial)
    for value in ('1.2.0-rc.2','1.2.0-rc.10','1.2.0'):
        make('bump','VERSION='+value)
        assert make('version').strip() == value
    catalog.write_bytes(initial)

    hookdir = repo/'.git/hooks'
    hookdir.mkdir(exist_ok=True)
    first, second = hookdir/'pre-commit', hookdir/'reference-transaction'
    git('config','core.hooksPath','custom-dir')
    make('install-hooks',fail=True)
    git('config','--unset','core.hooksPath')
    second.write_text('existing\n')
    make('install-hooks',fail=True)
    assert not first.exists() and second.read_text()=='existing\n'
    second.unlink()
    make('install-hooks')
    make('install-hooks')
    assert all(os.access(path, os.X_OK) for path in (first,second))
    # A true mismatch must warn, but neither a native tag nor a commit is blocked.
    git('tag','v1.1.0')
    assert 'already tagged' in git('commit','--allow-empty','-qm','Ordinary commit')
    assert 'already exists' in make('tag',fail=True)
    assert 'WARNING' not in git('tag','ci-abcdef')
    if reference_transactions(repo, env):
        for args in [('v1.1.1',),('-a','v1.1.1','-m','test')]:
            result = git('tag', *args)
            assert 'CI expects v1.1.0' in result, result
            assert 'WARNING' not in git('tag','-d','v1.1.1')
    make('bump-patch')
    assert 'Commit the bump first' in make('tag', fail=True)
    result = git('commit','--allow-empty','-qm','Unstaged bump')
    assert 'Staged version 1.1.0, working version 1.1.1' in result
    git('add','docs/catalog.json')
    assert 'Staged version 1.1.1' in git('commit','-qm','Bump')
    make('tag','TAG=v1.1.0',fail=True)
    assert 'v1.1.1' in make('tag-preview')
    assert not git('tag','--list','v1.1.1')
    assert 'Created local tag v1.1.1' in make('tag')
    assert git('cat-file','-t','v1.1.1').strip() == 'tag'
    assert git('rev-parse','v1.1.1^{}') == git('rev-parse','HEAD')
    make('tag',fail=True)
    if reference_transactions(repo, env):
        # The target, not the current working tree, determines the expected version.
        assert 'CI expects v1.1.0' in git('tag','v1.2.0','HEAD~1')
    saved = first.read_bytes()
    first.write_bytes(saved + b'# local changes\n')
    make('uninstall-hooks',fail=True)
    assert second.exists() and first.read_bytes()!=saved
    first.write_bytes(saved)
    make('uninstall-hooks')
    assert not first.exists() and not second.exists()
    print('PASS  Make help, previews, bumps, local tags and nonblocking Git reminders')


def reference_transactions(repo, env):
    version = subprocess.check_output(['git', 'version'], cwd=repo, env=env, text=True)
    return tuple(map(int,version.split()[2].split('.')[:2])) >= (2,28)


if __name__ == '__main__':
    if not shutil.which('git') and '--optional' in sys.argv:
        print('SKIP  Git unavailable for local release workflow tests')
    else:
        with tempfile.TemporaryDirectory() as tmp:
            verify(Path(tmp)/'working copy')
