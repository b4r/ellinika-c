"""Shared spellings and lookup rules for all catalog consumers."""
import re
import unicodedata

GREEK={
'α':'a','β':'b','γ':'g','δ':'d','ε':'e','ζ':'z','η':'h','θ':'th','ι':'i','κ':'k','λ':'l','μ':'m','ν':'n','ξ':'x','ο':'o','π':'p','ρ':'r','σ':'s','ς':'s','τ':'t','υ':'y','φ':'f','χ':'ch','ψ':'ps','ω':'w'
}
def norm(s:str)->str:
    s=unicodedata.normalize('NFD',s.casefold())
    out=[]
    for ch in s:
        if unicodedata.category(ch)=='Mn': continue
        out.append(GREEK.get(ch,ch if ord(ch)<128 else ''))
    return ''.join(out)


def spellings(e):
    if e.get('aliasable', True):
        yield e['greek']
        if e.get('short'):
            yield e['short']
        if e.get('legacy_greek'):
            yield e['legacy_greek']


def editor_entries(data):
    return [dict(e, greek=g) for e in data['entries'] for g in spellings(e)]


def greek_identifier(name):
    """Preferred spellings use Greek letters, ASCII digits and underscores."""
    return (name.isidentifier() and unicodedata.normalize('NFC', name) == name
            and any('GREEK' in unicodedata.name(c, '') for c in name)
            and all(c in '_0123456789' or
                    (c.isalpha() and 'GREEK' in unicodedata.name(c, '')) for c in name))


def validate_shorts(entries):
    # The CLI folds case, accents, final sigma and Greek transliterations.
    # An abbreviation may fold to its own C symbol, never another entry.
    used = {}
    for entry in entries:
        name = entry['greek']
        if not entry.get('aliasable', True):
            name = name.removeprefix('#')
        if not greek_identifier(name):
            raise ValueError(f'Invalid Greek spelling for {entry["id"]}: {name!r}')
        legacy = entry.get('legacy_greek')
        if legacy is not None and (not legacy.isidentifier() or
                unicodedata.normalize('NFC', legacy) != legacy or
                not re.search('[a-zA-Z]', legacy) or not re.search('[α-ωΑ-Ωά-ώ]', legacy)):
            raise ValueError(f'Invalid compatibility spelling: {legacy!r}')
        for key in [entry['id'], entry['greek'], entry['c'], *entry.get('c_aliases', []), legacy]:
            if not key:
                continue
            used.setdefault(norm(key), set()).add(entry['id'])
    for entry in entries:
        if 'legacy_greek' in entry:
            for name in (entry['greek'], entry['legacy_greek']):
                if used[norm(name)] - {entry['id']}:
                    raise ValueError(f'Ambiguous migrated spelling: {name!r}')
        if 'short' not in entry:
            continue
        name = entry['short']
        if (not entry.get('aliasable', True) or not greek_identifier(name)
                or len(name) >= len(entry['greek'])):
            raise ValueError(f'Invalid Greek abbreviation for {entry["id"]}: {name!r}')
        keys = used.setdefault(norm(name), set())
        if keys - {entry['id']}:
            raise ValueError(f'Ambiguous Greek abbreviation {name!r} for {entry["id"]}: {sorted(keys)}')
        keys.add(entry['id'])


def abbreviated(code, full, short):
    # Replace the featured identifier only, never strings or comments.
    def replace(m):
        return short if m.group()==full else m.group()
    tokens = r"""//[^\n]*|/\*[\s\S]*?\*/|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|\b[^\W\d]\w*"""
    result = re.sub(tokens, replace, code)
    if result == code:
        raise RuntimeError(f"No executable occurrence of {full}")
    return result
