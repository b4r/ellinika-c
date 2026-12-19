"""Check release naming and the versions users see after a build."""
import json
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from project_version import CATALOG, check_ref, check_tag, project_version


def rejected(function, *args):
    try:
        function(*args)
    except ValueError:
        return
    raise AssertionError(f'Unexpectedly accepted {args!r}')


def test_policy():
    for value in ('0.1.0', '1.0.0', '12.3.4-rc.1', '1.2.3-beta-2'):
        version = project_version({'project': {'version': value}})
        check_tag(version, 'v' + value)
        check_ref(version, 'refs/tags/v' + value)
        rejected(check_tag, version, value)
        rejected(check_ref, version, 'refs/tags/v' + value + '-extra')
    for invalid in ('1.0', 'v1.0.0', '1.02.0', '1.0.0-rc.01', '1.0.0-',
                    '1.0.0+build', '1.0.0\n', '', 42):
        rejected(project_version, {'project': {'version': invalid}})
    for ref in ('refs/heads/v2.0.0', 'refs/pull/42/merge', 'refs/tags/ci-abcdef'):
        check_ref('1.0.0', ref)
    rejected(check_ref, '1.2.0', 'refs/tags/v1.1.0')
    rejected(check_ref, '1.2.0-rc.1', 'refs/tags/v1.2.0')


def read_json(path):
    return json.loads(path.read_text(encoding='utf-8'))


def test_outputs():
    version = project_version(read_json(CATALOG))
    binary = ROOT / 'build' / ('ellinika-c.exe' if os.name == 'nt' else 'ellinika-c')
    reports = [subprocess.check_output([binary, arg], encoding='utf-8').strip()
               for arg in ('--version', 'version', 'έκδοση')]
    assert len(set(reports)) == 1 and reports[0].startswith(f'ellinika-c {version} ('), reports

    docs = ROOT / 'docs'
    title = f'Ελληνικά-C {version}'
    guides = [docs / name for name in ('history.txt', 'learn.txt', 'diagnostics.txt')]
    guides.extend(docs.glob('standards-*.txt'))
    for guide in guides:
        assert guide.read_bytes().startswith(f'{title} — '.encode()), guide

    site = docs / 'site'
    html = list(site.rglob('*.html'))
    for index in ('index.html', 'en/index.html', 'el/index.html'):
        assert site / index in html, index
    for page in html:
        assert f'<footer>{title} ·'.encode() in page.read_bytes(), page

    manual = list((ROOT / 'man').glob('*.[17]'))
    assert len(manual) > 1 and ROOT / 'man/ellinika-c.1' in manual
    for page in manual:
        with page.open(encoding='utf-8') as stream:
            assert f'"{title}"' in stream.readline(), page

    editor = ROOT / 'editor'
    manifests = list(editor.rglob('manifest.json'))
    assert len(manifests) >= 6
    for path in manifests:
        assert read_json(path)['ellinika_c_version'] == version, path
    assert read_json(editor / 'vscode/package.json')['version'] == version
    print(f'PASS version {version} across CLI, {len(html)} HTML pages, {len(manual)} man pages, '
          f'{len(guides)} guides and {len(manifests)} editor manifests')


if __name__ == '__main__':
    test_policy()
    test_outputs()
