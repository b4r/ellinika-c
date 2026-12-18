"""Shared spellings and lookup rules for all catalog consumers."""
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


def editor_entries(data):
    return [dict(e, greek=g) for e in data['entries'] for g in spellings(e)]


def validate_shorts(entries):
    # The CLI folds case, accents, final sigma and Greek transliterations.
    # An abbreviation may fold to its own C symbol, never another entry.
    used = {}
    for entry in entries:
        for key in [entry['id'], entry['greek'], entry['c'], *entry.get('c_aliases', [])]:
            used.setdefault(norm(key), set()).add(entry['id'])
    for entry in entries:
        if 'short' not in entry:
            continue
        name = entry['short']
        if (not entry.get('aliasable', True) or not name.isidentifier()
                or len(name) >= len(entry['greek'])
                or unicodedata.normalize('NFC', name) != name
                or not any('GREEK' in unicodedata.name(c, '') for c in name)
                or any(c != '_' and not c.isdecimal() and 'GREEK' not in unicodedata.name(c, '') for c in name)):
            raise ValueError(f'Invalid Greek abbreviation for {entry["id"]}: {name!r}')
        keys = used.setdefault(norm(name), set())
        if keys - {entry['id']}:
            raise ValueError(f'Ambiguous Greek abbreviation {name!r} for {entry["id"]}: {sorted(keys)}')
        keys.add(entry['id'])
