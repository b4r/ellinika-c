"""Rebuilding the Greek vocabulary must leave existing headers usable."""
from pathlib import Path
import json
import sys
import tempfile
from unittest.mock import patch

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
import build

data = json.loads((root/'docs/catalog.json').read_text(encoding='utf-8'))
with tempfile.TemporaryDirectory() as tmp, patch.object(build, 'ROOT', Path(tmp)):
    directory = Path(tmp)/'include/ellinika-c'
    build.generate_headers(data)
    original = {p.name:p.read_bytes() for p in directory.glob('*.h*')}
    assert {'ελληνικά.h','ελληνικά.hpp','ellinika.hpp','ellinika_literals.h'} <= original.keys()
    extra = directory/'local.h'
    extra.write_text('/* user header */')
    stale = directory/'ellinika_obsolete.h'
    stale.write_text('/* Generated Ελληνικά-C aliases for <obsolete.h>. */')
    with patch.object(build, 'write_headers', side_effect=RuntimeError('test interruption')):
        try:
            build.generate_headers(data)
        except RuntimeError as err:
            assert str(err) == 'test interruption'
        else:
            raise AssertionError('staged generation did not run')
    assert all((directory/name).read_bytes() == text for name,text in original.items())
    changed = directory/'ellinika_language.h'
    changed.write_text('/* earlier version */')
    build.generate_headers(data)
    assert all((directory/name).read_bytes() == text for name,text in original.items())
    assert extra.read_text() == '/* user header */' and not stale.exists()
print('PASS  interrupted and successful header refresh')
