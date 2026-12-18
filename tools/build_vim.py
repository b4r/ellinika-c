#!/usr/bin/env python3
from __future__ import annotations
import json, pathlib, re

from vocabulary import editor_entries
from standard_profiles import STANDARD_KEYS, lifecycle_for

ROOT = pathlib.Path(__file__).resolve().parents[1]
CATALOG = ROOT / 'docs' / 'catalog.json'
OUT = ROOT / 'editor' / 'vim'
VIM_SYNTAX_KEYWORD_MAX_BYTES = 80

def chunks(items, n=18):
    items=list(items)
    for i in range(0,len(items),n):
        yield items[i:i+n]

def vim_regex_literal(text: str) -> str:
    """Escape a literal alias for the /.../ delimiter used by :syntax match."""
    return text.replace('\\', r'\\').replace('/', r'\/')

def add_syntax_terms(lines, group, values, indent=''):
    """Emit fast :syntax keyword entries where Vim can store the keyword.

    Vim documents an 80-character keyword limit, but with UTF-8 Greek the
    implementation's practical boundary is 80 bytes.  Longer aliases must be
    emitted as boundary-safe :syntax match expressions or they silently fail
    to highlight even though the generated syntax file looks correct.
    """
    short=[v for v in values if len(v.encode('utf-8')) <= VIM_SYNTAX_KEYWORD_MAX_BYTES]
    long=[v for v in values if len(v.encode('utf-8')) > VIM_SYNTAX_KEYWORD_MAX_BYTES]
    for chunk in chunks(short):
        lines.append('%ssyntax keyword %s %s' % (indent, group, ' '.join(chunk)))
    for value in long:
        lines.append(r'%ssyntax match %s /\<%s\>/' % (indent, group, vim_regex_literal(value)))
    return len(short),len(long)

def classify(e):
    kind=e.get('kind','')
    cat=e.get('category','')
    c=e.get('c','')
    if cat=='language':
        if c in {'if','else','switch','case','default'}:
            return 'Conditional'
        if c in {'for','while','do'}:
            return 'Repeat'
        if c in {'break','continue','goto','return','_Static_assert'}:
            return 'Statement'
        if c in {'char','double','float','int','long','short','signed','unsigned','void','_Bool','_Complex','_Imaginary','_BitInt','_Decimal32','_Decimal64','_Decimal128','typeof','typeof_unqual','_Atomic'}:
            return 'Type'
        if c in {'struct','union','enum'}:
            return 'Structure'
        if c in {'auto','const','constexpr','extern','inline','register','restrict','static','typedef','volatile','_Thread_local'}:
            return 'StorageClass'
        if c in {'sizeof','_Alignof'}:
            return 'Operator'
        return 'Keyword'
    if 'type-alias' in kind or kind in {'typedef-alias','tag-alias'} or cat=='types':
        return 'Type'
    if kind in {'operator-alias'} or cat=='expressions':
        return 'Operator'
    if kind in {'entry-point','function-alias','function-macro','function-or-macro-alias'}:
        return 'Function'
    if kind in {'constant-alias'} or cat=='constants':
        return 'Constant'
    if kind=='keyword':
        return 'Keyword'
    if 'macro' in kind:
        return 'Macro'
    return 'Identifier'

def write(path: pathlib.Path, text: str):
    path.parent.mkdir(parents=True,exist_ok=True)
    path.write_text(text,encoding='utf-8')

def main():
    data=json.loads(CATALOG.read_text(encoding='utf-8'))
    aliases = editor_entries(data)
    groups={k:[] for k in ['Conditional','Repeat','Statement','Type','StorageClass','Structure','Keyword','Function','Constant','Operator','Macro','Identifier']}
    for e in aliases:
        groups[classify(e)].append(e['greek'])
    for vals in groups.values():
        vals.sort(key=lambda s:s.casefold())

    lifecycle={key:lifecycle_for(aliases,key) for key in STANDARD_KEYS}

    syntax=[
        '" Ελληνικά-C syntax support. Generated from docs/catalog.json; do not edit by hand.',
        '" The real C syntax is loaded first, then Greek aliases are layered on top.',
        'if exists("b:current_syntax")',
        '  finish',
        'endif',
        '',
        'runtime! syntax/c.vim',
        'unlet! b:current_syntax',
        '',
        'let s:ellinika_c_standard = tolower(get(b:, "ellinika_c_standard", get(g:, "ellinika_c_standard", "c23")))',
        'if index(["knr", "c89", "c90", "c95", "c99", "c11", "c17", "c23", "c2y"], s:ellinika_c_standard) < 0',
        '  let s:ellinika_c_standard = "c23"',
        'endif',
        'let b:ellinika_c_standard_effective = s:ellinika_c_standard',
        '',
    ]
    vim_groups={
        'Conditional':'ellinikaCConditional',
        'Repeat':'ellinikaCRepeat',
        'Statement':'ellinikaCStatement',
        'Type':'ellinikaCType',
        'StorageClass':'ellinikaCStorageClass',
        'Structure':'ellinikaCStructure',
        'Keyword':'ellinikaCKeyword',
        'Function':'ellinikaCFunction',
        'Constant':'ellinikaCConstant',
        'Operator':'ellinikaCOperator',
        'Macro':'ellinikaCMacro',
        'Identifier':'ellinikaCIdentifier',
    }
    emitted_keyword_count=0
    emitted_match_count=0
    for key in ['Conditional','Repeat','Statement','Type','StorageClass','Structure','Keyword','Function','Constant','Operator','Macro','Identifier']:
        vals=groups[key]
        nk,nm=add_syntax_terms(syntax,vim_groups[key],vals)
        emitted_keyword_count+=nk
        emitted_match_count+=nm
        if vals:
            syntax.append('')
    syntax += [
        '" Give the Ελληνικά-C umbrella/include path a project-specific semantic group.',
        r'syntax match ellinikaCHeader /ellinika-c\/[^>"]\+/ containedin=cIncluded',
        r'syntax match ellinikaCHeader /\<\%(ελληνικά\|ellinika\)\.h\>/ containedin=cIncluded',
        '',
        '" Standard/lifecycle overlays are target-profile aware. They intentionally come',
        '" after normal semantic aliases so unavailable/deprecated/removed state wins.',
    ]
    for idx,key in enumerate(STANDARD_KEYS):
        syntax.append(('if' if idx == 0 else 'elseif') + f' s:ellinika_c_standard ==# "{key}"')
        add_syntax_terms(syntax,'ellinikaCUnavailable',lifecycle[key]['unavailable'],indent='  ')
        add_syntax_terms(syntax,'ellinikaCDeprecated',lifecycle[key]['deprecated'],indent='  ')
        add_syntax_terms(syntax,'ellinikaCRemoved',lifecycle[key]['removed'],indent='  ')
    syntax += [
        'endif',
        '',
    ]
    syntax += [
        'highlight default link ellinikaCConditional Conditional',
        'highlight default link ellinikaCRepeat Repeat',
        'highlight default link ellinikaCStatement Statement',
        'highlight default link ellinikaCType Type',
        'highlight default link ellinikaCStorageClass StorageClass',
        'highlight default link ellinikaCStructure Structure',
        'highlight default link ellinikaCKeyword Keyword',
        'highlight default link ellinikaCFunction Function',
        'highlight default link ellinikaCConstant Constant',
        'highlight default link ellinikaCOperator Operator',
        'highlight default link ellinikaCMacro Macro',
        'highlight default link ellinikaCIdentifier Identifier',
        'highlight default link ellinikaCHeader Special',
        'highlight default link ellinikaCUnavailable Error',
        'highlight default link ellinikaCDeprecated WarningMsg',
        'highlight default link ellinikaCRemoved Error',
        '',
        'let b:current_syntax = "ellinika-c"',
        '',
    ]
    write(OUT/'syntax'/'ellinika-c.vim','\n'.join(syntax))

    ftdetect=r'''" Ελληνικά-C filetype detection.
" Keep detection in Vim's canonical ftdetect path so it works during normal
" filetype startup without requiring plugin/ellinika-c.vim to be sourced first.
function! s:DetectEllinikaC() abort
  if &l:filetype ==# 'ellinika-c'
    return
  endif
  if &l:filetype !=# '' && &l:filetype !=# 'c' && &l:filetype !=# 'ellinika-c'
    return
  endif
  let l:name = expand('%:t')
  if l:name =~# '\.ellinika\.c$' || l:name =~# '\.ελληνικά\.c$'
    setlocal filetype=ellinika-c
    return
  endif
  let l:last = min([line('$'), 120])
  if l:last <= 0
    return
  endif
  for l:line in getline(1, l:last)
    let l:trim = substitute(l:line, '^\s*', '', '')
    if l:trim =~# '^#\s*include' && (stridx(l:trim, 'ellinika-c/') >= 0 || stridx(l:trim, 'ελληνικά.h') >= 0 || stridx(l:trim, 'ellinika.h') >= 0)
      setlocal filetype=ellinika-c
      return
    endif
  endfor
endfunction

augroup filetypedetect
  autocmd BufRead,BufNewFile *.ellinika.c,*.ελληνικά.c setlocal filetype=ellinika-c
  autocmd BufRead,BufNewFile,BufWritePost *.c call <SID>DetectEllinikaC()
augroup END
'''
    write(OUT/'ftdetect'/'ellinika-c.vim',ftdetect)

    plugin=r'''" Ελληνικά-C fallback detection for Vim setups with filetype detection disabled.
" The canonical detector lives in ftdetect/ellinika-c.vim. This plugin mirrors
" the content check so a normal plugin-enabled Vim can still recognize existing
" .c files even when `filetype off` is present in the editor configuration.
if exists('g:loaded_ellinika_c_plugin')
  finish
endif
let g:loaded_ellinika_c_plugin = 1

function! s:DetectEllinikaCPluginFallback() abort
  if &l:filetype ==# 'ellinika-c'
    return
  endif
  if &l:filetype !=# '' && &l:filetype !=# 'c'
    return
  endif
  let l:name = expand('%:t')
  if l:name =~# '\.ellinika\.c$' || l:name =~# '\.ελληνικά\.c$'
    setlocal filetype=ellinika-c
    return
  endif
  let l:last = min([line('$'), 120])
  if l:last <= 0
    return
  endif
  for l:line in getline(1, l:last)
    let l:trim = substitute(l:line, '^\s*', '', '')
    if l:trim =~# '^#\s*include' && (stridx(l:trim, 'ellinika-c/') >= 0 || stridx(l:trim, 'ελληνικά.h') >= 0 || stridx(l:trim, 'ellinika.h') >= 0)
      setlocal filetype=ellinika-c
      return
    endif
  endfor
endfunction

augroup ellinika_c_plugin_detect
  autocmd!
  autocmd BufReadPost,BufNewFile,BufWritePost *.c call <SID>DetectEllinikaCPluginFallback()
augroup END
'''
    write(OUT/'plugin'/'ellinika-c.vim',plugin)

    ftplugin=r'''" Ελληνικά-C is genuine C underneath, so inherit Vim's C ftplugin.
if exists('b:did_ftplugin')
  finish
endif
runtime! ftplugin/c.vim
let b:did_ftplugin = 1
let b:undo_ftplugin = get(b:, 'undo_ftplugin', '') . ' | silent! delcommand EllinikaCStandard | unlet! b:ellinika_c_standard b:ellinika_c_standard_effective | setlocal commentstring< comments< suffixesadd<' 
setlocal commentstring=//\ %s
setlocal comments=s1:/*,mb:*,ex:*/,://
setlocal suffixesadd=.c,.h

function! s:EllinikaCSetStandard(...) abort
  if a:0 == 0 || a:1 ==# ''
    echo 'Ελληνικά-C target standard: ' . get(b:, 'ellinika_c_standard_effective', get(g:, 'ellinika_c_standard', 'c23'))
    return
  endif
  let l:standard = tolower(a:1)
  if index(['knr', 'c89', 'c90', 'c95', 'c99', 'c11', 'c17', 'c23', 'c2y'], l:standard) < 0
    echoerr 'EllinikaCStandard: use knr, c89, c90, c95, c99, c11, c17, c23, or c2y'
    return
  endif
  let b:ellinika_c_standard = l:standard
  syntax clear
  unlet! b:current_syntax
  runtime! syntax/ellinika-c.vim
  echo 'Ελληνικά-C target standard: ' . l:standard
endfunction

function! s:EllinikaCStandardComplete(A, L, P) abort
  return filter(['knr', 'c89', 'c90', 'c95', 'c99', 'c11', 'c17', 'c23', 'c2y'], 'v:val =~# "^" . a:A')
endfunction

command! -buffer -nargs=? -complete=customlist,<SID>EllinikaCStandardComplete EllinikaCStandard call <SID>EllinikaCSetStandard(<f-args>)
'''
    write(OUT/'ftplugin'/'ellinika-c.vim',ftplugin)

    indent=r'''" Ελληνικά-C keeps C grammar and therefore reuses Vim's C indentation.
if exists('b:did_indent')
  finish
endif
runtime! indent/c.vim
let b:did_indent = 1
'''
    write(OUT/'indent'/'ellinika-c.vim',indent)

    readme=f'''# Ελληνικά-C Vim / Neovim support

Generated from the same `docs/catalog.json` that drives the Ελληνικά-C reference.
This package contains {len(aliases):,} usable Greek aliases and deliberately reuses
Vim's normal C syntax/indentation before layering Greek vocabulary on top.

## Install with Ελληνικά-C

For Vim:

```sh
ellinika-c editor vim ~/.vim
```

For Neovim (the config directory is part of its runtimepath):

```sh
ellinika-c editor nvim ~/.config/nvim
```

You may export somewhere else first and inspect the files before installing:

```sh
ellinika-c editor vim ./ellinika-c-vim
```

## Test the installed editor runtime

```sh
ellinika-c editor test all
ellinika-c editor test vim
ellinika-c editor test nvim
```

`all` runs each editor that is installed and prints missing editors as `SKIP`.
An explicitly requested missing editor is an error; Ελληνικά-C never turns absence
into a compatibility claim.

## Detection

Files named `*.ellinika.c` or `*.ελληνικά.c` are unambiguous Ελληνικά-C files.
Ordinary `*.c` files are also detected when the first 120 lines contain the
Ελληνικά-C umbrella include, such as:

```c
#include <ellinika-c/ελληνικά.h>
```

Manual activation always works:

```vim
:setfiletype ellinika-c
```

The plugin does not hard-code colors. It links semantic groups to your active
colorscheme's standard `Statement`, `Type`, `Function`, `Constant`, `Operator`,
`Macro`, and `Identifier` groups.  Deprecated names link to `WarningMsg` and a
name unavailable or removed names link to `Error`; the colorscheme still
chooses the actual colors.

## C edition-aware lifecycle highlighting

The default editor target is C23.  Set a global default in vimrc:

```vim
let g:ellinika_c_standard = 'c17'
```

or switch only the current buffer and immediately refresh its syntax:

```vim
:EllinikaCStandard knr
:EllinikaCStandard c89
:EllinikaCStandard c90
:EllinikaCStandard c95
:EllinikaCStandard c99
:EllinikaCStandard c11
:EllinikaCStandard c17
:EllinikaCStandard c23
:EllinikaCStandard c2y
```

For example, `αρχική_τιμή_ατομικού` (`ATOMIC_VAR_INIT`) is ordinary in C11,
deprecated in C17, and removed in C23.  The syntax layer reflects that lifecycle
without changing compilation semantics.
'''
    write(OUT/'README.md',readme)

    doc=f'''*ellinika-c.txt*  Ελληνικά-C Vim/Neovim support

===============================================================================
CONTENTS                                                     *ellinika-c*

1. Overview ................................................. |ellinika-c-overview|
2. Installation ............................................. |ellinika-c-install|
3. Detection ................................................ |ellinika-c-detection|
4. Highlight groups ......................................... |ellinika-c-groups|
5. Indentation ............................................... |ellinika-c-indent|
6. C edition / lifecycle highlighting ....................... |ellinika-c-standard|
7. Runtime self-test ......................................... |ellinika-c-test|

===============================================================================
1. Overview                                             *ellinika-c-overview*

Ελληνικά-C is real ISO C with Greek vocabulary layered over it. The editor
support therefore loads Vim's normal C syntax first, then highlights the Greek
aliases generated from the same catalog as the reference manual.

The generated syntax file currently contains {len(aliases):,} usable aliases.
No colors are hard-coded; the current colorscheme remains authoritative.

===============================================================================
2. Installation                                         *ellinika-c-install*

Vim:
>
  ellinika-c editor vim ~/.vim
<
Neovim:
>
  ellinika-c editor nvim ~/.config/nvim
<
Or export to a temporary directory first for inspection.

===============================================================================
3. Detection                                           *ellinika-c-detection*

The filetype is `ellinika-c`.

The plugin detects:
  - *.ellinika.c
  - *.ελληνικά.c
  - ordinary *.c files whose first 120 lines contain an Ελληνικά-C include

Manual selection:
>
  :setfiletype ellinika-c
<
===============================================================================
4. Highlight groups                                       *ellinika-c-groups*

  ellinikaCConditional -> Conditional
  ellinikaCRepeat      -> Repeat
  ellinikaCStatement   -> Statement
  ellinikaCType        -> Type
  ellinikaCStorageClass -> StorageClass
  ellinikaCStructure   -> Structure
  ellinikaCKeyword     -> Keyword
  ellinikaCFunction    -> Function
  ellinikaCConstant    -> Constant
  ellinikaCOperator    -> Operator
  ellinikaCMacro       -> Macro
  ellinikaCIdentifier  -> Identifier
  ellinikaCHeader      -> Special
  ellinikaCDeprecated  -> WarningMsg
  ellinikaCUnavailable -> Error
  ellinikaCRemoved     -> Error

These are semantic links only. Use your normal Vim colorscheme to choose the
actual colors.

===============================================================================
5. Indentation                                           *ellinika-c-indent*

Ελληνικά-C retains C grammar, braces, operators and statement structure.
The filetype therefore intentionally reuses Vim's standard C indentation.

===============================================================================
6. C edition / lifecycle highlighting                 *ellinika-c-standard*

The syntax layer defaults to C23 for lifecycle warnings.  Set a global default:
>
  let g:ellinika_c_standard = 'c17'
<
Or change the current buffer and reload its Ελληνικά-C syntax immediately:
>
  :EllinikaCStandard c11
  :EllinikaCStandard c17
  :EllinikaCStandard c23
:EllinikaCStandard c2y
<
The command with no argument prints the current target edition.

Lifecycle highlighting is informative only.  It does not alter the compiler
mode.  For example, ATOMIC_VAR_INIT is normal in C11, deprecated in C17 and
removed in C23, so its Greek alias changes group accordingly.

===============================================================================
7. Runtime self-test                                      *ellinika-c-test*

Run installed editor executables against a private exported Ελληνικά-C runtime:
>
  ellinika-c editor test all
  ellinika-c editor test vim
  ellinika-c editor test nvim
<
A missing editor is SKIP under `all`; asking for that editor explicitly returns
an error. PASS therefore means that editor actually executed the runtime.

vim:tw=78:ts=8:noet:ft=help:norl:
'''
    write(OUT/'doc'/'ellinika-c.txt',doc)
    tags='''ellinika-c\tellinika-c.txt\t/*ellinika-c*\nellinika-c-overview\tellinika-c.txt\t/*ellinika-c-overview*\nellinika-c-install\tellinika-c.txt\t/*ellinika-c-install*\nellinika-c-detection\tellinika-c.txt\t/*ellinika-c-detection*\nellinika-c-groups\tellinika-c.txt\t/*ellinika-c-groups*\nellinika-c-indent\tellinika-c.txt\t/*ellinika-c-indent*\nellinika-c-standard\tellinika-c.txt\t/*ellinika-c-standard*\nellinika-c-test\tellinika-c.txt\t/*ellinika-c-test*\n'''
    write(OUT/'doc'/'tags',tags)

    manifest={
        'schema':1,
        'generated_from':'docs/catalog.json',
        'ellinika_c_version':data['project']['version'],
        'alias_count':len(aliases),
        'vim_keyword_alias_count':emitted_keyword_count,
        'vim_regex_alias_count':emitted_match_count,
        'vim_keyword_max_bytes':VIM_SYNTAX_KEYWORD_MAX_BYTES,
        'max_alias_utf8_bytes':max(len(e['greek'].encode('utf-8')) for e in aliases),
        'groups':{k:len(v) for k,v in groups.items()},
        'standards':list(STANDARD_KEYS),
        'lifecycle':{key:{name:len(values) for name,values in lifecycle[key].items()} for key in STANDARD_KEYS},
        'files':[
            'syntax/ellinika-c.vim','ftdetect/ellinika-c.vim','plugin/ellinika-c.vim',
            'ftplugin/ellinika-c.vim','indent/ellinika-c.vim','doc/ellinika-c.txt','doc/tags','README.md'
        ]
    }
    write(OUT/'manifest.json',json.dumps(manifest,ensure_ascii=False,indent=2)+'\n')
    print(f'generated Vim/Neovim support for {len(aliases)} aliases')

if __name__=='__main__':
    main()
