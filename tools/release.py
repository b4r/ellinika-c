"""Local release helpers. The catalog stays the sole version source."""
import argparse
import json
import os
from pathlib import Path
import re
import stat
import subprocess
import sys
import tempfile

from project_version import CATALOG, check_tag, project_version

ROOT = CATALOG.parents[1]
PARTS = ('major', 'minor', 'patch')


def precedence(version):
    """Compare validated SemVer strings, including numeric prerelease identifiers."""
    core, _, suffix = version.partition('-')
    labels = tuple((0, int(x)) if x.isdigit() else (1, x) for x in suffix.split('.'))
    return tuple(map(int, core.split('.'))), not suffix, labels


def increment(version, part):
    fields = list(map(int, version.partition('-')[0].split('.')))
    i = PARTS.index(part)
    fields[i] += 1
    fields[i+1:] = [0] * (2-i)
    return '.'.join(map(str, fields))


def preview(version):
    print(f'Current version {version}  (tag v{version})')
    for part, purpose in [('patch', 'fixes'), ('minor', 'new features'), ('major', 'breaking changes')]:
        print(f'  make bump-{part:<7} {increment(version, part):<15} {purpose}')
    print(f'  make bump VERSION={increment(version, "minor")}-rc.1   choose an exact higher version')
    if '-' in version:
        print(f'  make bump VERSION={version.partition("-")[0]}   finalize this prerelease')
    print('Preview only. Choose one command above when preparing a release.')


def bump(part, exact):
    before = CATALOG.read_bytes()
    data = json.loads(before)
    old = project_version(data)
    if part and exact:
        raise ValueError('Choose a single bump target or use make bump VERSION=X.Y.Z.')
    if not part and not exact:
        preview(old)
        return
    new = increment(old, part) if part else exact
    data['project']['version'] = new
    project_version(data)
    if precedence(new) <= precedence(old):
        raise ValueError(f'Choose a version higher than {old}. No changes made.')
    # Preserve the formatting, line endings and unrelated edits in the catalog.
    pattern = rb'("version"\s*:\s*")' + re.escape(old.encode()) + rb'"'
    after, count = re.subn(pattern, lambda m: m[1] + new.encode() + b'"', before)
    if count != 1 or json.loads(after) != data:
        raise ValueError('Cannot isolate project.version. No changes made.')
    with tempfile.NamedTemporaryFile(dir=CATALOG.parent, delete=False) as out:
        temp = Path(out.name)
        out.write(after)
    try:
        temp.chmod(stat.S_IMODE(CATALOG.stat().st_mode))
        if CATALOG.read_bytes() != before:
            raise ValueError('Catalog changed during the bump. Retry after reviewing the file.')
        os.replace(temp, CATALOG)
    finally:
        temp.unlink(missing_ok=True)
    print(f'Updated project.version from {old} to {new}. The release tag will be v{new}.')
    print('Review the generated files, run make test, then commit before running make tag.')


def git(*args):
    result = subprocess.run(['git', *args], cwd=ROOT, capture_output=True, encoding='utf-8')
    if result.returncode:
        raise ValueError(result.stderr.strip() or 'Git command failed.')
    return result.stdout.strip()


def check_repo():
    if Path(git('rev-parse', '--show-toplevel')).resolve() != ROOT:
        raise ValueError('Run this target in the root of the Ελληνικά-C Git repository.')


def tag(version, proposed, create):
    check_repo()
    head = git('rev-parse', '--verify', 'HEAD')
    committed = project_version(json.loads(git('show', head + ':docs/catalog.json')))
    if committed != version:
        raise ValueError(f'HEAD has {committed}, the catalog has {version}. Commit the bump first.')
    if git('status', '--porcelain', '--untracked-files=no'):
        raise ValueError('Review and commit tracked changes before tagging HEAD.')
    name = 'v' + committed
    if proposed:
        check_tag(committed, proposed)
    if git('tag', '--list', name):
        raise ValueError(f'{name} already exists. Run make bump to see the next versions.')
    print(f'{name}  {head[:12]}  (committed project.version {committed})')
    if create:
        git('tag', '-a', '-m', 'Ελληνικά-C ' + name, name, head)
        print(f'Created local tag {name}. Nothing was pushed.')
    else:
        print('Preview only. Run make tag to create this local annotated tag.')


def hooks(install):
    check_repo()
    configured = subprocess.run(['git', 'config', '--get', 'core.hooksPath'], cwd=ROOT,
                                capture_output=True, text=True)
    if configured.returncode != 1:
        raise ValueError('Custom or unreadable core.hooksPath. No changes made. '
                         'The standalone reminders are in tools/hooks/.')
    dest = ROOT / git('rev-parse', '--git-path', 'hooks')
    if dest.is_symlink():
        raise ValueError('Refusing to edit a symlinked Git hooks directory.')
    actions = []
    for name in ('pre-commit', 'reference-transaction'):
        source = (ROOT / 'tools' / 'hooks' / name).read_bytes().replace(b'\r\n', b'\n')
        target = dest / name
        if target.is_symlink() or (target.exists() and
                (not target.is_file() or target.read_bytes() != source)):
            raise ValueError(f'Existing or modified {target} preserved. No changes made.')
        if install or target.exists():
            actions.append((target, source))
    for target, source in actions:
        if install:
            dest.mkdir(parents=True, exist_ok=True)
            if not target.exists():
                with target.open('xb') as f:
                    f.write(source)
            target.chmod(0o755)
        else:
            target.unlink()
    print('Local version reminders enabled. Remove with make uninstall-hooks.' if install
          else 'Local version reminders removed.')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('action', choices=['bump', 'tag', 'tag-preview', 'install-hooks',
                                           'uninstall-hooks', 'help', 'summary'])
    parser.add_argument('--part', choices=PARTS)
    parser.add_argument('--exact', default='')
    parser.add_argument('--tag', default='')
    args = parser.parse_args()
    try:
        if args.action == 'bump':
            bump(args.part, args.exact)
        elif args.action.endswith('-hooks'):
            hooks(args.action == 'install-hooks')
        else:
            version = project_version(json.loads(CATALOG.read_bytes()))
            if args.action in ('tag', 'tag-preview'):
                tag(version, args.tag, args.action == 'tag')
            elif args.action == 'summary':
                print(f'\nΕλληνικά-C {version}    make help  ·  make test  ·  make install')
                print('Version    make version  ·  make bump (preview)  ·  make install-hooks (reminders)')
                print('Choose one when needed    make bump-patch  ·  make bump-minor  ·  make bump-major')
                print('After the release commit    make tag-preview  ·  make tag (local only)')
            else:
                print((ROOT / 'tools' / 'make-help.txt').read_text(encoding='utf-8'))
                preview(version)
                print(f'\nCompare the working version with a proposed tag using make check-version TAG=v{version}.')
    except (OSError, ValueError, KeyError, TypeError) as error:
        sys.exit(f'error: {error}')


if __name__ == '__main__':
    main()
