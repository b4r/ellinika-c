"""Read the project version and check the matching GitHub release tag."""
import argparse
import json
from pathlib import Path
import re

CATALOG = Path(__file__).resolve().parents[1] / 'docs' / 'catalog.json'
# Release tags use SemVer core and optional prerelease identifiers. CI tracks
# the commit separately, so build metadata is outside this project's format.
NUMBER = r'(?:0|[1-9][0-9]*)'
IDENT = rf'(?:{NUMBER}|[0-9]*[A-Za-z-][0-9A-Za-z-]*)'
VERSION = re.compile(rf'{NUMBER}\.{NUMBER}\.{NUMBER}(?:-{IDENT}(?:\.{IDENT})*)?')


def project_version(data):
    value = data['project']['version']
    if not isinstance(value, str) or not VERSION.fullmatch(value):
        raise ValueError(f'Invalid project.version {value!r} in docs/catalog.json. '
                         'Use MAJOR.MINOR.PATCH with an optional suffix such as -rc.1.')
    return value


def check_tag(version, tag):
    if tag != 'v' + version:
        raise ValueError(f'Release tag {tag!r} does not match project.version {version!r}. '
                         f'Expected v{version} for this commit.')


def check_ref(version, ref):
    # Development builds, branches, pull requests and unrelated tags have no
    # numbered release. Keep the existing v-prefixed GitHub publication policy.
    if re.match(r'refs/tags/v[0-9]', ref):
        check_tag(version, ref.removeprefix('refs/tags/'))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--tag', help='require an exact v-prefixed release tag')
    group.add_argument('--ref', help='check a GitHub ref if it is a numbered release')
    args = parser.parse_args()
    try:
        version = project_version(json.loads(CATALOG.read_text(encoding='utf-8')))
        if args.tag is not None:
            check_tag(version, args.tag)
        if args.ref is not None:
            check_ref(version, args.ref)
    except (ValueError, KeyError) as error:
        parser.error(str(error))
    print(version)


if __name__ == '__main__':
    main()
