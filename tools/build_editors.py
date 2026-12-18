#!/usr/bin/env python3
from __future__ import annotations

import html
import json
import pathlib
import plistlib
import re
import uuid

from build_vim import classify
from vocabulary import editor_entries
from standard_profiles import STANDARD_KEYS, profile_label, profile_extension, lifecycle_for

ROOT = pathlib.Path(__file__).resolve().parents[1]
CATALOG = ROOT / 'docs' / 'catalog.json'
EDITOR_ROOT = ROOT / 'editor'

GROUP_ORDER = [
    'Conditional','Repeat','Statement','Type','StorageClass','Structure',
    'Keyword','Function','Constant','Operator','Macro','Identifier'
]

TEXTMATE_SCOPES = {
    'Conditional': 'keyword.control.conditional.ellinika-c',
    'Repeat': 'keyword.control.loop.ellinika-c',
    'Statement': 'keyword.control.flow.ellinika-c',
    'Type': 'storage.type.ellinika-c',
    'StorageClass': 'storage.modifier.ellinika-c',
    'Structure': 'storage.type.struct.ellinika-c',
    'Keyword': 'keyword.other.ellinika-c',
    'Function': 'support.function.ellinika-c',
    'Constant': 'constant.language.ellinika-c',
    'Operator': 'keyword.operator.word.ellinika-c',
    'Macro': 'support.constant.macro.ellinika-c',
    'Identifier': 'variable.language.ellinika-c',
}

KATE_STYLES = {
    'Conditional': ('Control Flow', 'dsControlFlow'),
    'Repeat': ('Control Flow', 'dsControlFlow'),
    'Statement': ('Control Flow', 'dsControlFlow'),
    'Type': ('Data Type', 'dsDataType'),
    'StorageClass': ('Keyword', 'dsKeyword'),
    'Structure': ('Data Type', 'dsDataType'),
    'Keyword': ('Keyword', 'dsKeyword'),
    'Function': ('Function', 'dsFunction'),
    'Constant': ('Constant', 'dsConstant'),
    'Operator': ('Operator', 'dsOperator'),
    'Macro': ('Macro', 'dsPreprocessor'),
    'Identifier': ('Built In', 'dsBuiltIn'),
}

STANDARD_LABELS = {key:profile_label(key) for key in STANDARD_KEYS}
def profile_file_tag(key): return 'KNR' if key == 'knr' else key.upper()


def write(path: pathlib.Path, text: str):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding='utf-8')


def load_model():
    data = json.loads(CATALOG.read_text(encoding='utf-8'))
    aliases = editor_entries(data)
    groups = {k: [] for k in GROUP_ORDER}
    for e in aliases:
        groups[classify(e)].append(e['greek'])
    for values in groups.values():
        values.sort(key=lambda s: s.casefold())
    lifecycle = {key:lifecycle_for(aliases,key) for key in STANDARD_KEYS}
    return data, aliases, groups, lifecycle


def chunks(values, n=60):
    values = list(values)
    for i in range(0, len(values), n):
        yield values[i:i+n]


def onig_literal(text: str) -> str:
    # All current aliases are letters/digits/underscore, but keep this generic.
    return re.escape(text)


def onig_words(values) -> str:
    # Unlike \b, this explicitly treats Greek Unicode letters and underscore as
    # identifier constituents on all Oniguruma-based editors we target.
    body = '|'.join(onig_literal(v) for v in sorted(values, key=lambda s: (-len(s), s.casefold())))
    return rf'(?<![\p{{L}}\p{{N}}_])(?:{body})(?![\p{{L}}\p{{N}}_])'


def textmate_patterns(groups, lifecycle, standard):
    pats = []
    life = lifecycle[standard]
    for vals, scope in [
        (life['removed'], 'invalid.illegal.removed.ellinika-c'),
        (life['deprecated'], 'invalid.deprecated.ellinika-c'),
        (life['unavailable'], 'invalid.illegal.unavailable.ellinika-c'),
    ]:
        for ch in chunks(vals, 40):
            if ch:
                pats.append({'name': scope, 'match': onig_words(ch)})

    # Match a complete project include before the base C grammar sees '#'. This
    # lets the path itself get a project-specific scope without leaking matching
    # into ordinary C strings/comments.
    pats.append({
        'name': 'meta.preprocessor.include.ellinika-c',
        'match': r'^(\s*)(#\s*include\s*)([<"])(ellinika-c/[^>"\r\n]+|(?:ελληνικά|ellinika)\.h)([>"])',
        'captures': {
            '2': {'name': 'keyword.control.directive.include.c'},
            '3': {'name': 'punctuation.definition.string.begin.c'},
            '4': {'name': 'entity.name.section.include.ellinika-c'},
            '5': {'name': 'punctuation.definition.string.end.c'},
        },
    })
    for key in GROUP_ORDER:
        for ch in chunks(groups[key], 60):
            if ch:
                pats.append({'name': TEXTMATE_SCOPES[key], 'match': onig_words(ch)})
    pats.append({'include': 'source.c'})
    return pats


def grammar_json(groups, lifecycle, standard, *, name=None, scope=None, file_types=True):
    label = STANDARD_LABELS[standard]
    obj = {
        'name': name or f'Ελληνικά-C ({label})',
        'scopeName': scope or f'source.c.ellinika-c.{standard}',
        'patterns': textmate_patterns(groups, lifecycle, standard),
        'repository': {},
    }
    if file_types:
        obj['fileTypes'] = ['ellinika.c', 'ελληνικά.c']
        obj['firstLineMatch'] = r'^\s*#\s*include\s*[<"](?:ellinika-c/|(?:ελληνικά|ellinika)\.h)'
    return obj


def generate_vscode(data, aliases, groups, lifecycle):
    out = EDITOR_ROOT / 'vscode'
    version = data['project']['version']
    grammar_files = {}
    ids = {std:('ellinika-c' if std=='c23' else f'ellinika-c-{std}') for std in STANDARD_KEYS}
    for std in STANDARD_KEYS:
        path = out/'syntaxes'/f'ellinika-c-{std}.tmLanguage.json'
        obj = grammar_json(groups, lifecycle, std, name=f'Ελληνικά-C ({STANDARD_LABELS[std]})', scope=f'source.c.ellinika-c.{std}', file_types=False)
        write(path, json.dumps(obj, ensure_ascii=False, indent=2)+'\n')
        grammar_files[std] = path.relative_to(out).as_posix()

    language_config = {
        'comments': {'lineComment':'//','blockComment':['/*','*/']},
        'brackets': [['{','}'],['[',']'],['(',')']],
        'autoClosingPairs': [
            {'open':'{','close':'}'}, {'open':'[','close':']'}, {'open':'(','close':')'},
            {'open':'"','close':'"','notIn':['string']}, {'open':"'",'close':"'",'notIn':['string','comment']},
        ],
        'surroundingPairs': [['{','}'],['[',']'],['(',')'],['"','"'],["'","'"]],
    }
    write(out/'language-configuration.json', json.dumps(language_config, ensure_ascii=False, indent=2)+'\n')

    package = {
        'name': 'ellinika-c',
        'displayName': 'Ελληνικά-C',
        'description': 'Greek vocabulary syntax highlighting for real ISO C.',
        'version': version,
        'publisher': 'ellinika-c',
        'license': 'MIT',
        'engines': {'vscode':'^1.74.0'},
        'categories': ['Programming Languages'],
        'main': './extension.js',
        'activationEvents': ['onLanguage:c']+[f'onLanguage:{ids[std]}' for std in STANDARD_KEYS]+['onCommand:ellinikaC.selectStandard'],
        'contributes': {
            'languages': [
                {
                    'id':'ellinika-c', 'aliases':['Ελληνικά-C','Ellinika-C'],
                    'extensions':['.ellinika.c','.ελληνικά.c'],
                    'configuration':'./language-configuration.json'
                },
                *[{'id':ids[std],'aliases':[f'Ελληνικά-C ({STANDARD_LABELS[std]})'],'configuration':'./language-configuration.json'} for std in STANDARD_KEYS if std!='c23'],
            ],
            'grammars': [
                {'language':ids[std], 'scopeName':f'source.ellinika-c.{std}', 'path':'./'+grammar_files[std]}
                for std in STANDARD_KEYS
            ],
            'commands': [{'command':'ellinikaC.selectStandard','title':'Ελληνικά-C: Select C Standard'}],
            'configuration': {
                'title':'Ελληνικά-C',
                'properties': {
                    'ellinikaC.standard': {
                        'type':'string','enum':list(STANDARD_KEYS),'default':'c23',
                        'description':'C edition used for Ελληνικά-C lifecycle highlighting and automatic .c detection.'
                    }
                }
            }
        }
    }
    write(out/'package.json', json.dumps(package, ensure_ascii=False, indent=2)+'\n')

    extension_js = r'''const vscode = require('vscode');

const LANGUAGE_IDS = { knr:'ellinika-c-knr', c89:'ellinika-c-c89', c90:'ellinika-c-c90', c95:'ellinika-c-c95', c99:'ellinika-c-c99', c11:'ellinika-c-c11', c17:'ellinika-c-c17', c23:'ellinika-c', c2y:'ellinika-c-c2y' };
const INCLUDE_RE = /^\s*#\s*include\b.*(?:ellinika-c\/|ελληνικά\.h|ellinika\.h)/;

function configuredStandard() {
    const value = String(vscode.workspace.getConfiguration('ellinikaC').get('standard', 'c23')).toLowerCase();
    return Object.prototype.hasOwnProperty.call(LANGUAGE_IDS, value) ? value : 'c23';
}

function looksLikeEllinikaC(document) {
    if (!document || document.isUntitled && document.lineCount === 0) return false;
    const count = Math.min(document.lineCount, 120);
    for (let i = 0; i < count; i++) {
        if (INCLUDE_RE.test(document.lineAt(i).text)) return true;
    }
    return false;
}

async function applyDetectedLanguage(document) {
    if (!document || document.languageId !== 'c') return;
    if (!looksLikeEllinikaC(document)) return;
    await vscode.languages.setTextDocumentLanguage(document, LANGUAGE_IDS[configuredStandard()]);
}

async function selectStandard() {
    const editor = vscode.window.activeTextEditor;
    if (!editor) return;
    const chosen = await vscode.window.showQuickPick([
        {label:'K&R', value:'knr'}, {label:'C89', value:'c89'}, {label:'C90', value:'c90'}, {label:'C95', value:'c95'}, {label:'C99', value:'c99'}, {label:'C11', value:'c11'}, {label:'C17', value:'c17'}, {label:'C23', value:'c23'}, {label:'C2y (draft)', value:'c2y'}
    ], {placeHolder:'Ελληνικά-C historical/standard highlighting profile'});
    if (!chosen) return;
    await vscode.languages.setTextDocumentLanguage(editor.document, LANGUAGE_IDS[chosen.value]);
}

function activate(context) {
    context.subscriptions.push(vscode.commands.registerCommand('ellinikaC.selectStandard', selectStandard));
    context.subscriptions.push(vscode.workspace.onDidOpenTextDocument(doc => { void applyDetectedLanguage(doc); }));
    context.subscriptions.push(vscode.workspace.onDidSaveTextDocument(doc => { void applyDetectedLanguage(doc); }));
    for (const doc of vscode.workspace.textDocuments) void applyDetectedLanguage(doc);
}

function deactivate() {}
module.exports = { activate, deactivate };
'''
    write(out/'extension.js', extension_js)

    readme = f'''# Ελληνικά-C for Visual Studio Code

Generated from `docs/catalog.json` ({len(aliases):,} usable Greek aliases).
The extension layers Ελληνικά-C scopes over VS Code's ordinary C TextMate grammar and does not hard-code colors.

## Install

Copy this folder to a VS Code extension directory (for example `~/.vscode/extensions/ellinika-c-{version}` on desktop VS Code), then restart VS Code.

Files named `*.ellinika.c` and `*.ελληνικά.c` select Ελληνικά-C directly.  The small extension host also inspects the first 120 lines of ordinary `.c` documents and switches them when it finds an Ελληνικά-C include.

## C edition highlighting

`ellinikaC.standard` defaults to `c23` and controls the profile chosen when an ordinary `.c` file is auto-detected. Run **Ελληνικά-C: Select C Standard** to override the current editor explicitly; that manual choice is not reset on save.
This changes lifecycle coloring only; compilation remains controlled by your compiler invocation.

The eight generated grammars reuse standard TextMate scopes so the active VS Code theme chooses the actual colors. Removed names use `invalid.illegal.removed.ellinika-c`; deprecated names use `invalid.deprecated.ellinika-c`.
'''
    write(out/'README.md', readme)
    manifest = {
        'schema':1,'editor':'vscode','generated_from':'docs/catalog.json','ellinika_c_version':version,
        'alias_count':len(aliases),'groups':{k:len(v) for k,v in groups.items()},'lifecycle':lifecycle,
        'standards':list(STANDARD_KEYS),'base_grammar':'source.c','content_detection_lines':120,
        'files':['package.json','extension.js','language-configuration.json']+[grammar_files[s] for s in STANDARD_KEYS]
    }
    write(out/'manifest.json', json.dumps(manifest, ensure_ascii=False, indent=2)+'\n')


def kate_xml(groups, lifecycle, standard, version):
    label = STANDARD_LABELS[standard]
    ext = '*.ellinika.c;*.ελληνικά.c' if standard == 'c23' else f'*.{profile_extension(standard)}'
    lists = []
    life = lifecycle[standard]
    for name, values in [('Unavailable',life['unavailable']),('Deprecated',life['deprecated']),('Removed',life['removed'])]:
        if values:
            lists.append((name, values))
    for key in GROUP_ORDER:
        if groups[key]: lists.append((key, groups[key]))

    out = ['<?xml version="1.0" encoding="UTF-8"?>','<!DOCTYPE language>',
           f'<language name="Ελληνικά-C ({html.escape(label, quote=True)})" version="1" kateversion="5.53" section="Sources" extensions="{html.escape(ext, quote=True)}" priority="20" casesensitive="true" style="C" indenter="cstyle" author="Ελληνικά-C project" license="MIT">',
           '  <highlighting>']
    for name, values in lists:
        out.append(f'    <list name="{name}">')
        for v in values: out.append(f'      <item>{html.escape(v)}</item>')
        out.append('    </list>')
    out += ['    <contexts>','      <context name="Normal" attribute="Normal Text" lineEndContext="#stay">',
            '        <RegExpr attribute="Header" context="#stay" String="^\\s*#\\s*include\\s*[&lt;&quot;](?:ellinika-c/[^&gt;&quot;]+|(?:ελληνικά|ellinika)\\.h)[&gt;&quot;]" column="0"/>']
    if life['unavailable']: out.append('        <keyword String="Unavailable" attribute="Unavailable" context="#stay"/>')
    if life['removed']: out.append('        <keyword String="Removed" attribute="Removed" context="#stay"/>')
    if life['deprecated']: out.append('        <keyword String="Deprecated" attribute="Deprecated" context="#stay"/>')
    for key in GROUP_ORDER:
        if groups[key]: out.append(f'        <keyword String="{key}" attribute="{KATE_STYLES[key][0]}" context="#stay"/>')
    out += ['        <IncludeRules context="##C" includeAttrib="true"/>','      </context>','    </contexts>','    <itemDatas>',
            '      <itemData name="Normal Text" defStyleNum="dsNormal"/>',
            '      <itemData name="Header" defStyleNum="dsImport"/>',
            '      <itemData name="Unavailable" defStyleNum="dsError"/>',
            '      <itemData name="Deprecated" defStyleNum="dsWarning"/>',
            '      <itemData name="Removed" defStyleNum="dsAlert"/>']
    seen = set()
    for key in GROUP_ORDER:
        attr, style = KATE_STYLES[key]
        if attr in seen: continue
        seen.add(attr)
        out.append(f'      <itemData name="{attr}" defStyleNum="{style}"/>')
    out += ['    </itemDatas>','  </highlighting>','  <general>','    <comments>',
            '      <comment name="singleLine" start="//"/>',
            '      <comment name="multiLine" start="/*" end="*/"/>',
            '    </comments>','    <keywords casesensitive="1"/>','  </general>','</language>','']
    return '\n'.join(out)


def generate_kate(data, aliases, groups, lifecycle):
    out = EDITOR_ROOT/'kate'; version=data['project']['version']
    files=[]
    for std in STANDARD_KEYS:
        name='ellinika-c.xml' if std=='c23' else f'ellinika-c-{std}.xml'
        write(out/name, kate_xml(groups,lifecycle,std,version)); files.append(name)
    readme=f'''# Ελληνικά-C for Kate / KSyntaxHighlighting

Generated from `docs/catalog.json` ({len(aliases):,} usable Greek aliases) and layered over KDE's built-in C syntax via `IncludeRules context="##C"`.
No colors are hard-coded; KDE's default semantic styles and your active theme remain authoritative.

## Install

Copy the XML files into your user KSyntaxHighlighting directory. On a typical Linux desktop:

```sh
mkdir -p ~/.local/share/org.kde.syntax-highlighting/syntax
cp ellinika-c*.xml ~/.local/share/org.kde.syntax-highlighting/syntax/
```

Kate's current documentation also lists platform-specific locations for Flatpak, Snap, Windows and macOS. Restart Kate, or use `reload-highlighting` from Kate's command line after updating an existing definition.

`ellinika-c.xml` is the default C23 profile for `*.ellinika.c` / `*.ελληνικά.c`. K&R, C89, C90, C95, C99, C11, C17 and C2y profiles are available as separate highlighting modes so lifecycle warnings are deterministic. Ordinary `.c` files are intentionally not globally claimed by the syntax definition; choose **Ελληνικά-C (C23)** in Tools → Highlighting or use a Kate document variable when you want a conventional `.c` filename.
'''
    write(out/'README.md',readme)
    manifest={'schema':1,'editor':'kate','generated_from':'docs/catalog.json','ellinika_c_version':version,'alias_count':len(aliases),'groups':{k:len(v) for k,v in groups.items()},'lifecycle':lifecycle,'standards':list(STANDARD_KEYS),'base_syntax':'C','files':files}
    write(out/'manifest.json',json.dumps(manifest,ensure_ascii=False,indent=2)+'\n')


def sublime_yaml(groups,lifecycle,standard, *, default=False):
    label=STANDARD_LABELS[standard]
    lines=['%YAML 1.2','---',f'name: Ελληνικά-C ({label})']
    if default:
        lines += ['file_extensions:','  - ellinika.c','  - ελληνικά.c',"first_line_match: '^\\s*#\\s*include\\s*[<\"](?:ellinika-c/|(?:ελληνικά|ellinika)\\.h)'" ]
    lines += [f'scope: source.c.ellinika-c.{standard}','version: 2','extends: Packages/C++/C.sublime-syntax','contexts:','  main:','    - meta_prepend: true']
    life=lifecycle[standard]
    for vals,scope in [(life['unavailable'],'invalid.illegal.unavailable.ellinika-c'),(life['removed'],'invalid.illegal.removed.ellinika-c'),(life['deprecated'],'invalid.deprecated.ellinika-c')]:
        for ch in chunks(vals,40):
            if ch:
                lines += [f"    - match: '{onig_words(ch)}'",f'      scope: {scope}']
    # Full include match occurs at column zero before inherited C preprocessor rules.
    lines += ["    - match: '^(\\s*)(#\\s*include\\s*)([<\"])(ellinika-c/[^>\"\\r\\n]+|(?:ελληνικά|ellinika)\\.h)([>\"])'",
              '      captures:','        2: keyword.control.import.c','        4: entity.name.section.include.ellinika-c']
    for key in GROUP_ORDER:
        for ch in chunks(groups[key],60):
            if ch:
                lines += [f"    - match: '{onig_words(ch)}'",f'      scope: {TEXTMATE_SCOPES[key]}']
    lines += ['']
    return '\n'.join(lines)


def generate_sublime(data,aliases,groups,lifecycle):
    out=EDITOR_ROOT/'sublime'/'Ellinika-C'; version=data['project']['version']
    files=[]
    for std in STANDARD_KEYS:
        name='Ellinika-C.sublime-syntax' if std=='c23' else f'Ellinika-C-{profile_file_tag(std)}.sublime-syntax'
        write(out/name,sublime_yaml(groups,lifecycle,std,default=std=='c23')); files.append(name)
    settings={'standard':'c23'}
    write(out/'Ellinika-C.sublime-settings',json.dumps(settings,ensure_ascii=False,indent=2)+'\n')
    plugin=r'''import re
import sublime
import sublime_plugin

INCLUDE_RE = re.compile(r'^\s*#\s*include\b.*(?:ellinika-c/|ελληνικά\.h|ellinika\.h)', re.MULTILINE)
SYNTAXES = {
    'knr': 'Packages/Ellinika-C/Ellinika-C-KNR.sublime-syntax',
    'c89': 'Packages/Ellinika-C/Ellinika-C-C89.sublime-syntax',
    'c90': 'Packages/Ellinika-C/Ellinika-C-C90.sublime-syntax',
    'c95': 'Packages/Ellinika-C/Ellinika-C-C95.sublime-syntax',
    'c99': 'Packages/Ellinika-C/Ellinika-C-C99.sublime-syntax',
    'c11': 'Packages/Ellinika-C/Ellinika-C-C11.sublime-syntax',
    'c17': 'Packages/Ellinika-C/Ellinika-C-C17.sublime-syntax',
    'c23': 'Packages/Ellinika-C/Ellinika-C.sublime-syntax',
    'c2y': 'Packages/Ellinika-C/Ellinika-C-C2Y.sublime-syntax',
}

def configured_standard():
    value = str(sublime.load_settings('Ellinika-C.sublime-settings').get('standard', 'c23')).lower()
    return value if value in SYNTAXES else 'c23'

def looks_like_ellinika(view):
    name = view.file_name() or ''
    if not name.lower().endswith('.c'):
        return False
    last = min(view.size(), view.text_point(min(120, max(0, view.rowcol(view.size())[0])) + 1, 0))
    text = view.substr(sublime.Region(0, last))
    return INCLUDE_RE.search(text) is not None

def apply_detected(view):
    current = view.syntax()
    if current is not None and current.path.startswith('Packages/Ellinika-C/'):
        return
    if looks_like_ellinika(view):
        view.assign_syntax(SYNTAXES[configured_standard()])

class EllinikaCAutoDetect(sublime_plugin.EventListener):
    def on_load_async(self, view):
        apply_detected(view)
    def on_post_save_async(self, view):
        apply_detected(view)

class EllinikaCSetStandardCommand(sublime_plugin.TextCommand):
    def run(self, edit, standard='c23'):
        standard = str(standard).lower()
        if standard in SYNTAXES:
            self.view.assign_syntax(SYNTAXES[standard])
'''
    write(out/'ellinika_c.py',plugin); files.append('ellinika_c.py')
    commands=[{'caption':f'Ελληνικά-C: Highlight as {STANDARD_LABELS[std]}','command':'ellinika_c_set_standard','args':{'standard':std}} for std in STANDARD_KEYS]
    write(out/'Default.sublime-commands',json.dumps(commands,ensure_ascii=False,indent=2)+'\n');files.append('Default.sublime-commands')
    readme=f'''# Ελληνικά-C for Sublime Text 4

Generated from `docs/catalog.json` ({len(aliases):,} usable aliases). The syntax definitions inherit Sublime Text's built-in C grammar and prepend Ελληνικά-C semantic scopes; no colors are hard-coded.

## Install

Copy this whole `Ellinika-C` directory into Sublime Text's `Packages` directory. The package name must remain `Ellinika-C` because the tiny auto-detection plugin refers to that package path.

`*.ellinika.c` / `*.ελληνικά.c` use the C23 syntax directly. The plugin also inspects ordinary `.c` files for an Ελληνικά-C include. Set `standard` in `Ellinika-C.sublime-settings` to any of `knr`, `c89`, `c90`, `c95`, `c99`, `c11`, `c17`, `c23`, or `c2y` for newly auto-detected ordinary `.c` files; commands are also provided to switch the current view's lifecycle profile, and an explicit switch is not reset on save.

This package targets Sublime Text 4 because syntax inheritance via `extends` is used.
'''
    write(out/'README.md',readme);files.append('README.md')
    manifest={'schema':1,'editor':'sublime','generated_from':'docs/catalog.json','ellinika_c_version':version,'alias_count':len(aliases),'groups':{k:len(v) for k,v in groups.items()},'lifecycle':lifecycle,'standards':list(STANDARD_KEYS),'base_syntax':'Packages/C++/C.sublime-syntax','content_detection_lines':120,'files':files}
    write(out/'manifest.json',json.dumps(manifest,ensure_ascii=False,indent=2)+'\n')


def tm_plist_grammar(groups,lifecycle,standard, *, default=False):
    obj=grammar_json(groups,lifecycle,standard,name=f'Ελληνικά-C ({STANDARD_LABELS[standard]})',scope=f'source.c.ellinika-c.{standard}',file_types=default)
    obj['uuid']=str(uuid.uuid5(uuid.NAMESPACE_URL,f'https://ellinika-c.invalid/textmate/{standard}')).upper()
    return plistlib.dumps(obj,fmt=plistlib.FMT_XML,sort_keys=False).decode('utf-8')


def generate_textmate(data,aliases,groups,lifecycle):
    out=EDITOR_ROOT/'textmate'/'Ellinika-C.tmbundle';version=data['project']['version']
    syntaxes=[]
    uuids=[]
    for std in STANDARD_KEYS:
        name='Ellinika-C.tmLanguage' if std=='c23' else f'Ellinika-C-{profile_file_tag(std)}.tmLanguage'
        text=tm_plist_grammar(groups,lifecycle,std,default=std=='c23')
        write(out/'Syntaxes'/name,text);syntaxes.append('Syntaxes/'+name)
        uuids.append(plistlib.loads(text.encode())['uuid'])
    bundle_uuid=str(uuid.uuid5(uuid.NAMESPACE_URL,'https://ellinika-c.invalid/textmate/bundle')).upper()
    info={'name':'Ελληνικά-C','uuid':bundle_uuid,'description':'Greek vocabulary highlighting over real ISO C','contactEmailRot13':'','ordering':uuids}
    write(out/'info.plist',plistlib.dumps(info,fmt=plistlib.FMT_XML,sort_keys=False).decode('utf-8'))
    readme=f'''# Ελληνικά-C TextMate bundle

Generated from `docs/catalog.json` ({len(aliases):,} usable aliases). It includes the normal `source.c` grammar and layers Ελληνικά-C scopes on top without hard-coded colors.

Double-click `Ellinika-C.tmbundle` in Finder to install it in TextMate, or place it in a TextMate Bundles directory. The C23 grammar owns `*.ellinika.c` / `*.ελληνικά.c`; K&R/C89/C90/C95/C99/C11/C17/C2y variants can be selected manually for lifecycle-aware highlighting.

TextMate's grammar metadata only offers first-line content matching, so ordinary `.c` files whose Ελληνικά-C include occurs later in the file may need manual language selection. This is an editor limitation rather than a vocabulary limitation.
'''
    write(out/'README.md',readme)
    manifest={'schema':1,'editor':'textmate','generated_from':'docs/catalog.json','ellinika_c_version':version,'alias_count':len(aliases),'groups':{k:len(v) for k,v in groups.items()},'lifecycle':lifecycle,'standards':list(STANDARD_KEYS),'base_grammar':'source.c','files':['info.plist','README.md']+syntaxes}
    write(out/'manifest.json',json.dumps(manifest,ensure_ascii=False,indent=2)+'\n')


def generate_root_manifest(data,aliases,groups,lifecycle):
    manifest={
        'schema':1,'generated_from':'docs/catalog.json','ellinika_c_version':data['project']['version'],
        'alias_count':len(aliases),'groups':{k:len(v) for k,v in groups.items()},'lifecycle':lifecycle,'standards':list(STANDARD_KEYS),
        'editors':{
            'vim':{'path':'editor/vim','status':'runtime-tested when vim/nvim is installed'},
            'kate':{'path':'editor/kate','format':'KSyntaxHighlighting XML'},
            'vscode':{'path':'editor/vscode','format':'VS Code extension + TextMate JSON'},
            'sublime':{'path':'editor/sublime/Ellinika-C','format':'Sublime Text 4 inherited syntax'},
            'textmate':{'path':'editor/textmate/Ellinika-C.tmbundle','format':'TextMate bundle/plist grammar'},
        }
    }
    write(EDITOR_ROOT/'manifest.json',json.dumps(manifest,ensure_ascii=False,indent=2)+'\n')
    readme=f'''# Ελληνικά-C editor integrations

All editor vocabulary is generated from the same authoritative `docs/catalog.json` ({len(aliases):,} usable aliases). Editor packages may express the semantic categories differently, but they do not maintain independent word lists.

Generated targets:

- Vim / Neovim — native Vim syntax, filetype detection, indentation and help.
- Kate / KSyntaxHighlighting — XML definitions layered over the built-in C syntax.
- Visual Studio Code — extension with TextMate grammars plus ordinary `.c` include detection.
- Sublime Text 4 — inherited C syntax plus ordinary `.c` include detection plugin.
- TextMate — `.tmbundle` with K&R/C89/C90/C95/C99/C11/C17/C23 TextMate grammars.

The default lifecycle profile is C23. Historical/older profiles and the C2y draft profile are generated separately for editors that cannot change a grammar dynamically.
'''
    write(EDITOR_ROOT/'README.md',readme)


def main():
    data,aliases,groups,lifecycle=load_model()
    generate_kate(data,aliases,groups,lifecycle)
    generate_vscode(data,aliases,groups,lifecycle)
    generate_sublime(data,aliases,groups,lifecycle)
    generate_textmate(data,aliases,groups,lifecycle)
    generate_root_manifest(data,aliases,groups,lifecycle)
    print(f'generated Kate/VS Code/Sublime/TextMate support for {len(aliases)} aliases')

if __name__=='__main__':
    main()
