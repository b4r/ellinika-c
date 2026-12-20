#!/usr/bin/env python3
from __future__ import annotations
import argparse, json, pathlib, plistlib, sys, xml.etree.ElementTree as ET

GROUPS = ['Conditional','Repeat','Statement','Type','StorageClass','Structure','Keyword','Function','Constant','Operator','Macro','Identifier']
STANDARDS=('knr','c89','c90','c95','c99','c11','c17','c23','c2y')
LABEL={'knr':'KNR','c89':'C89','c90':'C90','c95':'C95','c99':'C99','c11':'C11','c17':'C17','c23':'C23','c2y':'C2Y'}


def load_json(p):
    return json.loads(pathlib.Path(p).read_text(encoding='utf-8'))


def assert_alias_coverage(label, text, aliases):
    missing=[a for a in aliases if a not in text]
    if missing:
        raise AssertionError(f'{label}: {len(missing)} aliases absent, first: {missing[:5]}')


def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('catalog',type=pathlib.Path)
    ap.add_argument('root',type=pathlib.Path,help='exported editor root containing vim/kate/vscode/sublime/textmate')
    ns=ap.parse_args(); root=ns.root
    cat=load_json(ns.catalog)
    aliases=[g for e in cat['entries'] if e.get('aliasable',True) for g in (e['greek'],e.get('short'),e.get('legacy_greek')) if g]
    aset=set(aliases)
    assert len(aset)==len(aliases)==3315

    top=load_json(root/'manifest.json')
    assert top['alias_count']==len(aliases)
    assert set(top['editors'])=={'vim','kate','vscode','sublime','textmate'}

    # Kate: XML well-formed, all base alias lists exactly cover the catalog, and
    # semantic styles are theme-owned (no literal colors).
    kate=root/'kate'
    for std in STANDARDS:
        name='ellinika-c.xml' if std=='c23' else f'ellinika-c-{std}.xml'
        tree=ET.parse(kate/name); xml=(kate/name).read_text(encoding='utf-8')
        assert 'color=' not in xml and 'backgroundColor=' not in xml
        lists={x.attrib['name']:[(i.text or '') for i in x.findall('item')] for x in tree.getroot().findall('./highlighting/list')}
        base=[]
        for g in GROUPS: base.extend(lists.get(g,[]))
        assert set(base)==aset and len(base)==len(aset), (name,len(base),len(set(base)))
        assert tree.getroot().find('.//IncludeRules[@context="##C"]') is not None
    km=load_json(kate/'manifest.json');assert km['alias_count']==len(aliases)

    # VS Code: three valid TextMate JSON grammars, ordinary-C inheritance,
    # extension metadata and JavaScript detector are present.
    vscode=root/'vscode'; pkg=load_json(vscode/'package.json')
    assert pkg['contributes']['configuration']['properties']['ellinikaC.standard']['enum']==list(STANDARDS)
    assert pkg['main']=='./extension.js'
    for std in STANDARDS:
        p=vscode/'syntaxes'/f'ellinika-c-{std}.tmLanguage.json'; obj=load_json(p); raw=p.read_text(encoding='utf-8')
        assert any(x.get('include')=='source.c' for x in obj['patterns'])
        assert_alias_coverage(f'VS Code {std}',raw,aliases)
    js=(vscode/'extension.js').read_text(encoding='utf-8')
    assert 'setTextDocumentLanguage' in js and '120' in js and 'ellinika-c\\/' in js
    vm=load_json(vscode/'manifest.json');assert vm['alias_count']==len(aliases)

    # Sublime: inherited C grammar, all aliases present in each standard profile,
    # detector/settings/commands shipped as one package directory.
    sublime=root/'sublime'/'Ellinika-C'
    for std in STANDARDS:
        name='Ellinika-C.sublime-syntax' if std=='c23' else f'Ellinika-C-{LABEL[std]}.sublime-syntax'
        raw=(sublime/name).read_text(encoding='utf-8')
        assert 'extends: Packages/C++/C.sublime-syntax' in raw
        assert 'scope: source.c.ellinika-c.' in raw
        assert_alias_coverage(f'Sublime {name}',raw,aliases)
    assert load_json(sublime/'Ellinika-C.sublime-settings')['standard']=='c23'
    sp=(sublime/'ellinika_c.py').read_text(encoding='utf-8')
    assert 'assign_syntax' in sp and "current.path.startswith('Packages/Ellinika-C/')" in sp
    sm=load_json(sublime/'manifest.json');assert sm['alias_count']==len(aliases)

    # TextMate: bundle/plists parse with stdlib plistlib and include source.c.
    tm=root/'textmate'/'Ellinika-C.tmbundle'
    info=plistlib.loads((tm/'info.plist').read_bytes()); assert info['name']=='Ελληνικά-C'
    for std in STANDARDS:
        name='Ellinika-C.tmLanguage' if std=='c23' else f'Ellinika-C-{LABEL[std]}.tmLanguage'
        p=tm/'Syntaxes'/name; obj=plistlib.loads(p.read_bytes()); raw=p.read_text(encoding='utf-8')
        assert any(x.get('include')=='source.c' for x in obj['patterns'])
        assert_alias_coverage(f'TextMate {name}',raw,aliases)
    tmm=load_json(tm/'manifest.json');assert tmm['alias_count']==len(aliases)

    # Shared lifecycle contract.
    assert set(top['lifecycle']['c17']['deprecated'])=={'αρχική_τιμή_ατομικού','ατ_τιμ'}
    assert top['lifecycle']['c17']['removed']==[] and top['lifecycle']['c17']['unavailable']
    assert len(top['lifecycle']['c90']['unavailable']) > len(top['lifecycle']['c99']['unavailable']) > len(top['lifecycle']['c11']['unavailable'])
    assert 'ενσωματωμένος' in top['lifecycle']['c90']['unavailable']
    assert top['lifecycle']['knr']['unavailable']==top['lifecycle']['c90']['unavailable']
    assert len(top['lifecycle']['c23']['deprecated'])==19
    assert len(top['lifecycle']['c23']['removed'])==2 and len(top['lifecycle']['c23']['unavailable'])==36
    assert top['lifecycle']['c2y']['unavailable']==[]
    assert top['standards']==list(STANDARDS)
    print(f'PASS editor packages: {len(aliases)} aliases across Kate, VS Code, Sublime Text, TextMate')
    return 0

if __name__=='__main__':
    raise SystemExit(main())
