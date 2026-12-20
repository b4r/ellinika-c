#!/usr/bin/env bash
set -euo pipefail

BIN="${1:-build/ellinika-c}"
BIN="$(realpath "$BIN")"
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TMP="$(mktemp -d)"
export ELLINIKA_EXPECTED_VERSION="$(python3 -c 'import json,sys; print(json.load(open(sys.argv[1],encoding="utf-8"))["project"]["version"])' "$ROOT/docs/catalog.json")"
trap 'rm -rf "$TMP"' EXIT

pass(){ printf 'PASS  %s\n' "$*"; }
fail(){ printf 'FAIL  %s\n' "$*" >&2; exit 1; }

# Linux release invariant. Other platform CI should replace this with the
# appropriate single-file/native-linkage assertion.
if [[ "$(uname -s)" == Linux ]]; then
  file "$BIN" | grep 'statically linked' >/dev/null || fail 'binary is not statically linked'
  if ldd "$BIN" 2>&1 | grep '=>' >/dev/null; then fail 'binary has dynamic dependencies'; fi
  pass 'static Linux binary'
fi

# Crucial self-contained test: after this copy, commands run with only the
# executable present. They cannot accidentally read docs/catalog/header files
# from the source tree.
cp "$BIN" "$TMP/ellinika-c"
cd "$TMP"

./ellinika-c version | grep -F "$ELLINIKA_EXPECTED_VERSION" >/dev/null
./ellinika-c learn | grep 'POINTERS ΚΑΙ ΜΝΗΜΗ' >/dev/null
./ellinika-c show δέσμευσε | grep '#define δέσμευσε malloc' >/dev/null
./ellinika-c show malloc | grep 'δέσμευσε  ->  malloc' >/dev/null
./ellinika-c show alignas | grep 'στοίχισε_ως' >/dev/null
./ellinika-c show '#include' | grep 'Τεκμηρίωση μόνο' >/dev/null
./ellinika-c show επιτυχία_νήματος | grep 'thrd_success' >/dev/null
./ellinika-c search ΜΝΗΜΗ | grep 'δέσμευσε -> malloc' >/dev/null
./ellinika-c history | grep 'C89 / C90' >/dev/null
./ellinika-c history | grep '<stdalign.h>' >/dev/null
pass 'embedded CLI manual/search/learning/history guide'
./ellinika-c βοήθεια | grep 'compile | μεταγλώττιση' >/dev/null || fail 'Greek help alias regression'
./ellinika-c πρόοδος | grep '1,593' >/dev/null || fail 'consolidated progress/handoff missing'
if ./ellinika-c complie >typo.out 2>typo.err; then fail 'typo command unexpectedly executed'; fi
grep -q 'compile' typo.err || fail 'command typo suggestion missing'
if ./ellinika-c show αποδεσμεφσε >show-typo.out 2>show-typo.err; then fail 'misspelled symbol unexpectedly matched exactly'; fi
grep -q 'αποδέσμευσε' show-typo.err || fail 'symbol typo suggestion missing'
pass 'bilingual CLI and Unicode-aware typo suggestions'
./ellinika-c πλατφόρμα | grep 'Linux x86-64' >/dev/null || fail 'embedded platform status missing'
./ellinika-c platform --schema > platform-validation.schema.json
python3 -m json.tool platform-validation.schema.json >/dev/null || fail 'embedded platform validation schema invalid'
./ellinika-c πλατφόρμα επικύρωση --json --έξοδος builtin-platform-validation.json --κείμενο builtin-platform-validation.txt > builtin-platform-validation.stdout
python3 - ./ellinika-c builtin-platform-validation.json builtin-platform-validation.stdout <<'PYBUILTINVALID'
import hashlib,json,sys
binary,report_path,stdout_path=sys.argv[1:]
expected=hashlib.sha256(open(binary,'rb').read()).hexdigest()
r=json.load(open(report_path,encoding='utf-8'))
s=json.load(open(stdout_path,encoding='utf-8'))
assert r['schema']==1 and r['ellinika_c_version']==__import__('os').environ['ELLINIKA_EXPECTED_VERSION'] and r['passed'] is True
assert r['binary']['sha256']==expected==s['binary']['sha256']
assert r.get('validator',{}).get('kind')=='builtin'
assert any(t['name']=='installed Vim/Neovim runtime self-test' and t['passed'] for t in r['tests'])
PYBUILTINVALID
grep -q '^Overall: PASS' builtin-platform-validation.txt || fail 'built-in platform validation text report missing PASS'
pass 'dependency-free exact-binary platform validation/status/schema'
cmp -s "$ROOT/tests/native-validate.py" "$ROOT/platform-kit/native-validate.py" || fail 'embedded/exported validation harness source drifted from tests/native-validate.py'
./ellinika-c πλατφόρμα κιτ platform-kit >/dev/null
[[ -f platform-kit/README.txt && -f platform-kit/native-validate.py && -f platform-kit/run-validation.sh && -f platform-kit/run-validation.ps1 ]] || fail 'native-validation kit export incomplete'
[[ -x platform-kit/native-validate.py && -x platform-kit/run-validation.sh ]] || fail 'native-validation kit executable modes missing'
python3 platform-kit/native-validate.py --help >/dev/null || fail 'exported native-validation harness is not runnable'
pass 'self-contained native-validation kit export'

./ellinika-c επεξεργαστής vim vim-runtime >/dev/null
./ellinika-c editor nvim nvim-runtime >/dev/null
for root in vim-runtime nvim-runtime; do
  [[ -f "$root/syntax/ellinika-c.vim" && -f "$root/ftdetect/ellinika-c.vim" && -f "$root/plugin/ellinika-c.vim" && -f "$root/ftplugin/ellinika-c.vim" && -f "$root/indent/ellinika-c.vim" && -f "$root/doc/ellinika-c.txt" && -f "$root/doc/tags" && -f "$root/manifest.json" ]] || fail "Vim/Neovim export incomplete: $root"
  if grep -Eq 'guifg=|ctermfg=|guibg=|ctermbg=' "$root/syntax/ellinika-c.vim"; then fail 'Vim syntax hard-coded colors instead of respecting colorscheme'; fi
done
python3 - "$ROOT/docs/catalog.json" vim-runtime/syntax/ellinika-c.vim vim-runtime/manifest.json <<'PYVIMCAT'
import json,re,sys
cat=json.load(open(sys.argv[1],encoding='utf-8'))
syntax=open(sys.argv[2],encoding='utf-8').read().splitlines()
manifest=json.load(open(sys.argv[3],encoding='utf-8'))
expected={g for e in cat['entries'] if e.get('aliasable',True) for g in (e['greek'],e.get('short'),e.get('legacy_greek')) if g}
base_groups={
    'ellinikaCConditional','ellinikaCRepeat','ellinikaCStatement','ellinikaCType',
    'ellinikaCStorageClass','ellinikaCStructure','ellinikaCKeyword','ellinikaCFunction',
    'ellinikaCConstant','ellinikaCOperator','ellinikaCMacro','ellinikaCIdentifier'
}
seen=[]
for line in syntax:
    if line.startswith('syntax keyword '):
        parts=line.split()
        if parts[2] in base_groups:seen.extend(parts[3:])
    elif line.startswith('syntax match ellinikaC'):
        parts=line.split()
        if parts[2] not in base_groups:continue
        m=re.search(r'/\\<(.+)\\>/',line)
        if m:
            seen.append(m.group(1).replace(r'\\/', '/').replace(r'\\\\','\\'))
assert set(seen)==expected, (len(set(seen)),len(expected),sorted(expected-set(seen))[:10],sorted(set(seen)-expected)[:10])
assert len(seen)==len(expected)==manifest['alias_count']==3315
long_names={g for g in expected if len(g.encode('utf-8'))>80}
assert manifest['vim_keyword_alias_count']==len(expected - long_names)
assert manifest['vim_regex_alias_count']==len(long_names)
assert manifest['vim_keyword_max_bytes']==80
assert manifest['max_alias_utf8_bytes']==max(len(g.encode('utf-8')) for g in expected)>80
assert manifest['lifecycle']['c17']=={'deprecated':2,'removed':0,'unavailable':1066}
assert manifest['lifecycle']['c23']=={'deprecated':19,'removed':2,'unavailable':36}
assert manifest['lifecycle']['c2y']=={'deprecated':19,'removed':2,'unavailable':0}
assert manifest['standards']==['knr','c89','c90','c95','c99','c11','c17','c23','c2y']
assert manifest['lifecycle']['c90']['unavailable']>manifest['lifecycle']['c99']['unavailable']>manifest['lifecycle']['c11']['unavailable']
PYVIMCAT
if command -v vim >/dev/null 2>&1; then
  ./ellinika-c editor test all > editor-self-test.txt || fail 'built-in editor runtime self-test failed'
  grep -Eq '^Vim +PASS' editor-self-test.txt || fail 'built-in Vim self-test did not validate installed Vim'
  grep -Eq '^Neovim +(PASS|SKIP)' editor-self-test.txt || fail 'Neovim self-test status missing'
  cat > vim-regression.vim <<VIMTEST
set nomore
set encoding=utf-8
set rtp^=$TMP/vim-runtime
filetype plugin indent on
syntax on
edit $ROOT/examples/hello.c
let s:ft=&l:filetype
let s:syntax=get(b:, 'current_syntax', '')
let s:cindent=&l:cindent
let s:typegroup=synIDattr(synID(3,1,1),'name')
let s:functiongroup=synIDattr(synID(7,5,1),'name')
let s:condgroup=synIDattr(synID(9,5,1),'name')
let s:returngroup=synIDattr(synID(12,5,1),'name')
help ellinika-c
let s:helpfile=expand('%:t')
redir! > $TMP/vim-regression.out
silent echo 'ft=' . s:ft
silent echo 'syntax=' . s:syntax
silent echo 'cindent=' . s:cindent
silent echo 'typegroup=' . s:typegroup
silent echo 'functiongroup=' . s:functiongroup
silent echo 'condgroup=' . s:condgroup
silent echo 'returngroup=' . s:returngroup
silent echo 'help=' . s:helpfile
redir END
qa!
VIMTEST
  vim -Nu NONE -n -es -S vim-regression.vim || fail 'headless Vim integration regression failed'
  grep -q '^ft=ellinika-c$' vim-regression.out || fail 'Vim content-aware filetype detection failed'
  grep -q '^syntax=ellinika-c$' vim-regression.out || fail 'Vim syntax did not load'
  grep -q '^cindent=1$' vim-regression.out || fail 'Vim C indentation inheritance missing'
  grep -q '^typegroup=ellinikaCType$' vim-regression.out || fail 'Vim Greek type highlighting missing'
  grep -q '^functiongroup=ellinikaCFunction$' vim-regression.out || fail 'Vim Greek function highlighting missing'
  grep -q '^condgroup=ellinikaCConditional$' vim-regression.out || fail 'Vim Greek conditional highlighting missing'
  grep -q '^returngroup=ellinikaCStatement$' vim-regression.out || fail 'Vim Greek statement highlighting missing'
  grep -q '^help=ellinika-c.txt$' vim-regression.out || fail 'Vim :help ellinika-c missing'

  # Reproduce a real ~/.vim installation instead of only injecting runtimepath
  # from inside a Vimscript. This catches startup-order regressions that the
  # old v0.23 test missed.
  mkdir -p vim-home/.vim
  cp -a vim-runtime/. vim-home/.vim/
  cat > vim-home/.vimrc <<'VIMHOMERC'
set encoding=utf-8
filetype plugin indent on
syntax on
VIMHOMERC
  HOME="$TMP/vim-home" vim -u "$TMP/vim-home/.vimrc" -n -es "$ROOT/examples/hello.c" \
    -c "redir! > $TMP/vim-home-detect.out" \
    -c "silent echo 'ft=' . &l:filetype" \
    -c "silent echo 'syntax=' . get(b:,'current_syntax','')" \
    -c 'redir END' -c 'qa!' || fail 'Vim ~/.vim installed-runtime detection regression failed'
  grep -q '^ft=ellinika-c$' vim-home-detect.out || fail 'Vim ~/.vim installation did not auto-detect Ελληνικά-C'
  grep -q '^syntax=ellinika-c$' vim-home-detect.out || fail 'Vim ~/.vim installation did not auto-load Ελληνικά-C syntax'

  # The plugin is a fallback for users who explicitly disable built-in
  # filetype detection but still allow normal Vim plugins to load.
  cat > vim-home/.vimrc <<'VIMHOMEFALLBACK'
set encoding=utf-8
filetype off
syntax on
VIMHOMEFALLBACK
  HOME="$TMP/vim-home" vim -u "$TMP/vim-home/.vimrc" -n -es "$ROOT/examples/hello.c" \
    -c "redir! > $TMP/vim-plugin-fallback.out" \
    -c "silent echo 'ft=' . &l:filetype" \
    -c 'redir END' -c 'qa!' || fail 'Vim plugin fallback detection regression failed'
  grep -q '^ft=ellinika-c$' vim-plugin-fallback.out || fail 'Vim plugin fallback did not detect Ελληνικά-C with filetype off'

  python3 - "$ROOT/docs/catalog.json" "$TMP/vim-all-aliases.c" <<'PYVIMALLSRC'
import json,sys
cat=json.load(open(sys.argv[1],encoding='utf-8'))
aliases=[g for e in cat['entries'] if e.get('aliasable',True) for g in (e['greek'],e.get('short'),e.get('legacy_greek')) if g]
with open(sys.argv[2],'w',encoding='utf-8') as f:
    f.write('#include <ellinika-c/ελληνικά.h>\n')
    for alias in aliases:f.write(alias+'\n')
PYVIMALLSRC
  cat > vim-all-aliases.vim <<VIMALL
set nomore
set encoding=utf-8
set rtp^=$TMP/vim-runtime
filetype plugin indent on
syntax on
edit $TMP/vim-all-aliases.c
let s:fail=[]
for s:n in range(2,line('$'))
  let s:token=getline(s:n)
  if s:token !=# ''
    let s:group=synIDattr(synID(s:n,1,1),'name')
    if s:group !~# '^ellinikaC'
      call add(s:fail,s:token . '=' . s:group)
    endif
  endif
endfor
call writefile(s:fail,'$TMP/vim-all-aliases.fail')
if len(s:fail) | cquit 31 | endif
qa!
VIMALL
  vim -Nu NONE -n -es -S vim-all-aliases.vim || { cat vim-all-aliases.fail >&2 || true; fail 'Vim did not actually highlight every generated alias'; }
  [[ ! -s vim-all-aliases.fail ]] || fail 'Vim all-alias syntax probe reported missing aliases'

  cat > vim-lifecycle.c <<'CVIMLIFE'
#include <ellinika-c/ελληνικά.h>
αρχική_τιμή_ατομικού
χρόνος_σε_στατικό_κείμενο
/* αν ακέραιος */
const char *s = "αν ακέραιος";
μεταβλητή_μου
CVIMLIFE
  cat > vim-lifecycle.vim <<VIMLIFE
set nomore
set encoding=utf-8
set rtp^=$TMP/vim-runtime
filetype plugin indent on
syntax on
edit $TMP/vim-lifecycle.c
let s:out=[]
call add(s:out,'standard=' . get(b:,'ellinika_c_standard_effective',''))
call add(s:out,'header=' . synIDattr(synID(1,11,1),'name'))
call add(s:out,'atomic23=' . synIDattr(synID(2,1,1),'name'))
call add(s:out,'ctime23=' . synIDattr(synID(3,1,1),'name'))
call add(s:out,'comment=' . synIDattr(synID(4,4,1),'name'))
call add(s:out,'string=' . synIDattr(synID(5,18,1),'name'))
call add(s:out,'user=' . synIDattr(synID(6,1,1),'name'))
silent EllinikaCStandard c17
call add(s:out,'atomic17=' . synIDattr(synID(2,1,1),'name'))
call add(s:out,'ctime17=' . synIDattr(synID(3,1,1),'name'))
silent EllinikaCStandard c11
call add(s:out,'atomic11=' . synIDattr(synID(2,1,1),'name'))
call writefile(s:out,'$TMP/vim-lifecycle.out')
qa!
VIMLIFE
  vim -Nu NONE -n -es -S vim-lifecycle.vim || fail 'Vim lifecycle/containment syntax regression failed'
  grep -q '^standard=c23$' vim-lifecycle.out || fail 'Vim default C edition is not C23'
  grep -q '^header=ellinikaCHeader$' vim-lifecycle.out || fail 'Vim Ελληνικά-C include-path highlighting missing'
  grep -q '^atomic23=ellinikaCRemoved$' vim-lifecycle.out || fail 'Vim C23 removed-name highlighting missing'
  grep -q '^ctime23=ellinikaCDeprecated$' vim-lifecycle.out || fail 'Vim C23 deprecated-name highlighting missing'
  grep -Eq '^comment=cComment' vim-lifecycle.out || fail 'Vim aliases leaked into comments'
  grep -Eq '^string=c(Cpp)?String' vim-lifecycle.out || fail 'Vim aliases leaked into strings'
  grep -q '^user=$' vim-lifecycle.out || fail 'Vim arbitrary Greek identifier was falsely highlighted as Ελληνικά-C vocabulary'
  grep -q '^atomic17=ellinikaCDeprecated$' vim-lifecycle.out || fail 'Vim C17 deprecated-name highlighting missing'
  grep -q '^ctime17=ellinikaCFunction$' vim-lifecycle.out || fail 'Vim C17 lifecycle overlay incorrectly affects ctime'
  grep -q '^atomic11=ellinikaCMacro$' vim-lifecycle.out || fail 'Vim C11 lifecycle overlay incorrectly marks ATOMIC_VAR_INIT'
  cat > explicit.ellinika.c <<'CVIMEXPLICIT'
int main(void) { return 0; }
CVIMEXPLICIT
  cat > plain-comment.c <<'CVIMPLAIN'
/* documentation mentions #include <ellinika-c/ελληνικά.h> but does not include it */
int main(void) { return 0; }
CVIMPLAIN
  cat > vim-detect-extra.vim <<VIMEXTRA
set nomore
set encoding=utf-8
set rtp^=$TMP/vim-runtime
filetype on
edit $TMP/explicit.ellinika.c
let s:explicit=&l:filetype
edit $TMP/plain-comment.c
let s:plain=&l:filetype
redir! > $TMP/vim-detect-extra.out
silent echo 'explicit=' . s:explicit
silent echo 'plain=' . s:plain
redir END
qa!
VIMEXTRA
  vim -Nu NONE -n -es -S vim-detect-extra.vim || fail 'Vim filename/content detection regression failed'
  grep -q '^explicit=ellinika-c$' vim-detect-extra.out || fail 'Vim explicit *.ellinika.c detection failed'
  grep -q '^plain=c$' vim-detect-extra.out || fail 'Vim falsely detected Ελληνικά-C from a comment mention'
  pass 'complete Vim filetype/syntax/lifecycle/indent/help integration'
else
  pass 'Vim/Neovim package export (native Vim runtime test unavailable)'
fi

./ellinika-c editor all editor-packages >/dev/null
python3 "$ROOT/tests/editor-validate.py" "$ROOT/docs/catalog.json" editor-packages || fail 'multi-editor syntax package validation failed'
diff -rq "$ROOT/editor" editor-packages >/dev/null || fail 'embedded editor export differs from generated source packages'
./ellinika-c editor kate kate-runtime >/dev/null
[[ -f kate-runtime/ellinika-c.xml && -f kate-runtime/ellinika-c-c11.xml && -f kate-runtime/ellinika-c-c17.xml ]] || fail 'Kate export incomplete'
./ellinika-c editor vscode vscode-runtime >/dev/null
[[ -f vscode-runtime/package.json && -f vscode-runtime/extension.js && -f vscode-runtime/syntaxes/ellinika-c-c23.tmLanguage.json ]] || fail 'VS Code export incomplete'
./ellinika-c editor sublime sublime-runtime >/dev/null
[[ -f sublime-runtime/Ellinika-C.sublime-syntax && -f sublime-runtime/ellinika_c.py ]] || fail 'Sublime Text export incomplete'
./ellinika-c editor textmate textmate-runtime >/dev/null
[[ -f textmate-runtime/info.plist && -f textmate-runtime/Syntaxes/Ellinika-C.tmLanguage ]] || fail 'TextMate export incomplete'
if command -v node >/dev/null 2>&1; then node --check vscode-runtime/extension.js >/dev/null || fail 'VS Code detector JavaScript syntax invalid'; fi
python3 -m py_compile sublime-runtime/ellinika_c.py || fail 'Sublime detector Python syntax invalid'
if command -v ruby >/dev/null 2>&1; then
  ruby -ryaml -e 'ARGV.each { |p| YAML.load_file(p) }' sublime-runtime/*.sublime-syntax >/dev/null || fail 'Sublime syntax YAML invalid'
  python3 - <<'PYEDITORREGEX'
import json, pathlib, plistlib
root=pathlib.Path('editor-packages'); patterns=[]
for p in (root/'vscode'/'syntaxes').glob('*.json'):
    x=json.loads(p.read_text(encoding='utf-8')); patterns += [q['match'] for q in x['patterns'] if 'match' in q]
for p in (root/'textmate'/'Ellinika-C.tmbundle'/'Syntaxes').glob('*.tmLanguage'):
    x=plistlib.loads(p.read_bytes()); patterns += [q['match'] for q in x['patterns'] if 'match' in q]
for p in (root/'sublime'/'Ellinika-C').glob('*.sublime-syntax'):
    for line in p.read_text(encoding='utf-8').splitlines():
        z=line.strip()
        if z.startswith("- match: '") and z.endswith("'"):
            patterns.append(z[len("- match: '"):-1].replace("''", "'"))
pathlib.Path('editor-regex-patterns.json').write_text(json.dumps(patterns,ensure_ascii=False),encoding='utf-8')
PYEDITORREGEX
  ruby -rjson -e 'JSON.parse(File.read(ARGV[0])).each { |x| Regexp.new(x) }' editor-regex-patterns.json || fail 'TextMate/Sublime regex compilation failed'
fi
pass 'catalog-generated Kate/VS Code/Sublime Text/TextMate syntax packages'

standards_knr="$(./ellinika-c standards knr)"
grep -q 'K&R C — pre-standard historical profile' <<<"$standards_knr" || fail 'K&R historical profile regression'
standards_c89="$(./ellinika-c standards c89)"
grep -q 'C89 — ANSI baseline' <<<"$standards_c89" || fail 'C89 profile regression'
standards_c90="$(./ellinika-c standards c90)"
grep -q 'C90 — first ISO edition' <<<"$standards_c90" || fail 'C90 profile regression'
standards_c95="$(./ellinika-c standards c95)"
grep -q 'C95 — Amendment 1 major changes documented: 3/3' <<<"$standards_c95" || fail 'C95 standards-evolution audit regression'
standards_c99="$(./ellinika-c standards c99)"
grep -q 'C99 — major edition changes documented: 54/54' <<<"$standards_c99" || fail 'C99 standards-evolution audit regression'
standards_c11="$(./ellinika-c standards c11)"
grep -q 'C11 — major edition changes documented: 15/15' <<<"$standards_c11" || fail 'C11 standards-evolution audit regression'
standards_c17="$(./ellinika-c standards c17)"
grep -q 'C17 — incorporated defect reports documented: 54/54' <<<"$standards_c17" || fail 'C17 DR audit regression'
grep -q 'DR 485: ATOMIC_VAR_INIT specification' <<<"$standards_c17" || fail 'C17 individual DR documentation regression'
standards_c23="$(./ellinika-c πρότυπα c23)"
grep -q 'C23 — major edition changes documented: 54/54' <<<"$standards_c23" || fail 'C23 standards-evolution audit regression'
grep -q 'C23 lifecycle — removed: 8/8' <<<"$standards_c23" || fail 'C23 removed lifecycle audit regression'
grep -q 'C23 lifecycle — deprecated: 9/9' <<<"$standards_c23" || fail 'C23 deprecated lifecycle audit regression'
standards_c2y="$(./ellinika-c standards c2y)"
grep -q 'DRAFT / WORK IN PROGRESS' <<<"$standards_c2y" || fail 'C2y draft profile label missing'
grep -q 'not a published standard' <<<"$standards_c2y" || fail 'C2y non-standard disclaimer missing'
pass 'K&R/C89/C90/C95/C99/C11/C17/C23 + C2y draft standards profiles'

for spec in "knr|15|gnu89|historical-dialect|0" "c89|15|c89|published-standard|1" "c90|15|c90|published-standard|1" "c95|18|iso9899:199409|published-amendment|1" "c99|24|c99|published-standard|1" "c11|29|c11|published-standard|1" "c17|29|c17|published-standard|1" "c23|31|c23|published-standard|1"; do
  IFS='|' read -r std hcount backend kind exact <<<"$spec"
  ./ellinika-c features --std "$std" --json > "features-$std.json"
  python3 - "$std" "$hcount" "$backend" "$kind" "$exact" "features-$std.json" <<'PYPROFILE'
import json,sys
std,hcount,backend,kind,exact,path=sys.argv[1:]
x=json.load(open(path,encoding='utf-8'))
assert x['standard_mode']==std and x['compiler']['mode_supported'] is True
assert x['compiler']['backend_mode']==backend
assert x['compiler']['profile_kind']==kind
assert x['compiler']['exact_standard_mode'] is (exact=='1')
assert len(x['headers'])==int(hcount) and all(x['headers'].values())
PYPROFILE
done
set +e
./ellinika-c features --std c2y --json > features-c2y.json
c2y_rc=$?
set -e
[[ "$c2y_rc" == 0 || "$c2y_rc" == 1 ]] || fail 'C2y feature probe returned invalid status'
python3 - "$c2y_rc" <<'PYC2YFEATURE'
import json,sys
x=json.load(open('features-c2y.json',encoding='utf-8'))
assert x['standard_mode']=='c2y'
assert x['compiler']['backend_mode'] in {'c2y','/std:clatest'}
assert x['compiler']['profile_kind']=='draft-work-in-progress'
assert x['compiler']['exact_standard_mode'] is False
assert x['compiler']['mode_supported'] is (int(sys.argv[1])==0)
PYC2YFEATURE
features_c11="$(./ellinika-c features --std c11)"
grep -Eq 'Compiler mode +c11 +YES' <<<"$features_c11" || fail 'C11 host mode feature probe regression'
grep -Eq 'Standard header availability: +29/29' <<<"$features_c11" || fail 'C11 header-age capability model regression'
if grep -q 'stdbit\.h' <<<"$features_c11"; then fail 'C11 capability report incorrectly probed C23 stdbit.h'; fi
if grep -q 'stdckdint\.h' <<<"$features_c11"; then fail 'C11 capability report incorrectly probed C23 stdckdint.h'; fi
./ellinika-c features --std c11 --json > features-c11.json
python3 - <<'PYC11FEATURES'
import json
x=json.load(open('features-c11.json',encoding='utf-8'))
assert x['standard_mode']=='c11' and x['compiler']['mode_supported'] is True
assert len(x['headers'])==29 and 'stdbit.h' not in x['headers'] and 'stdckdint.h' not in x['headers']
assert 'atomic_load' in x['api_probes'] and 'thrd_t' in x['api_probes'] and 'char16_t' in x['api_probes']
assert 'stdc_count_ones' not in x['api_probes'] and 'ckd_add' not in x['api_probes']
PYC11FEATURES

features="$(./ellinika-c features --std c23)"
grep -Eq 'Compiler mode +c23 +YES' <<<"$features" || fail 'C23 host mode feature probe regression'
grep -Eq 'stdbit\.h +YES' <<<"$features" || fail 'stdbit host feature probe regression'
grep -Eq 'Standard header availability: +31/31' <<<"$features" || fail 'all-header host feature probe regression'
grep -q '__STDC_VERSION__=' <<<"$features" || fail 'host macro probe regression'
./ellinika-c features --schema > features.schema.json
python3 -m json.tool features.schema.json >/dev/null || fail 'embedded feature schema invalid'
./ellinika-c features --std c23 --json > features.json
python3 - <<'PYFEATURES'
import json
x=json.load(open('features.json',encoding='utf-8'))
assert x['schema']==1 and x['ellinika_c_version']==__import__('os').environ['ELLINIKA_EXPECTED_VERSION']
assert x['compiler']['mode_supported'] is True
assert len(x['headers'])==31 and x['headers']['stdbit.h'] is True
assert 'stdc_count_ones' in x['api_probes']
PYFEATURES
export ELLINIKA_C_CACHE_DIR="$TMP/feature-cache"
./ellinika-c features --std c23 --cache >/dev/null 2>&1
./ellinika-c features --std c23 --cached > cached-features.json
cmp -s features.json cached-features.json || fail 'cached host report differs from live JSON schema/content'
./ellinika-c features --std c17 --save saved-c17.json >/dev/null 2>&1
python3 -m json.tool saved-c17.json >/dev/null || fail 'saved feature report is not valid JSON'
pass 'machine-readable and cached host capability reports'

cat > historical-c90.c <<'CHIST90'
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό)
{
    ακέραιος αριθμός = 7;
    εμφάνισε("historical=%d\n", αριθμός);
    επέστρεψε 0;
}
CHIST90
for std in c89 c90 c95; do
  ./ellinika-c compile historical-c90.c --std "$std" --output "historical-$std" >/dev/null
  [[ "$(./historical-$std)" == 'historical=7' ]] || fail "$std historical Greek bridge execution regression"
done
./ellinika-c compile historical-c90.c --std c99 --output historical-c99 >/dev/null
[[ "$(./historical-c99)" == 'historical=7' ]] || fail 'C99 direct Greek identifier compilation regression'
./ellinika-c preprocess historical-c90.c --std c90 > historical-c90.i
# Greek user identifiers are encoded deterministically for compilers whose selected C dialect cannot lex UCN/UTF-8 identifiers.
grep -q 'ellc_u_' historical-c90.i || fail 'pre-C99 Greek user-identifier ASCII encoding missing'
grep -q 'historical=%d' historical-c90.i || fail 'historical bridge altered string contents'
cat > historical-c95.c <<'CHIST95'
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό)
{
    ευρύς_χαρακτήρας γράμμα = L'A';
    επέστρεψε γράμμα == L'A' ? 0 : 1;
}
CHIST95
./ellinika-c compile historical-c95.c --std c95 --output historical-c95 >/dev/null
./historical-c95 || fail 'C95 wide-character historical bridge regression'
./ellinika-c compile historical-c95.c --std c90 --output historical-wchar-c90 >/dev/null
./historical-wchar-c90 || fail 'wchar_t must work with C90 stddef.h'
cat > historical-wcslen.c <<'CHISTLEN'
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό)
{
    επέστρεψε μήκος_ευρέος_κειμένου(L"AB") == 2 ? 0 : 1;
}
CHISTLEN
./ellinika-c compile historical-wcslen.c --std c95 --output historical-wcslen >/dev/null
./historical-wcslen || fail 'C95 wcslen execution failed'
if ./ellinika-c compile historical-wcslen.c --std c90 --output historical-c95-too-old >/dev/null 2>historical-c95-too-old.err; then fail 'C95-only wcslen alias compiled under C90'; fi
grep -q 'wcslen.*unavailable in c90 (C90)' historical-c95-too-old.err || fail 'C95-vs-C90 availability diagnostic missing'
cat > historical-knr.c <<'CHISTKNR'
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια()
{
    ακέραιος αριθμός = 3;
    εμφάνισε("knr=%d\n", αριθμός);
    επέστρεψε 0;
}
CHISTKNR
./ellinika-c compile historical-knr.c --std knr --output historical-knr >/dev/null 2>historical-knr.err
[[ "$(./historical-knr)" == 'knr=3' ]] || fail 'K&R historical Greek bridge execution regression'
grep -q 'gnu89 compatibility mode' historical-knr.err || fail 'K&R compatibility disclaimer missing'
cat > historical-too-new.c <<'CHISTNEW'
#include <ellinika-c/ελληνικά.h>
ενσωματωμένος ακέραιος f(κενό) { επέστρεψε 1; }
CHISTNEW
if ./ellinika-c compile historical-too-new.c --std c90 --output historical-too-new >/dev/null 2>historical-too-new.err; then fail 'C99-only inline alias compiled under C90'; fi
grep -q 'inline.*unavailable in c90 (C90)' historical-too-new.err || fail 'historical bridge newer-symbol diagnostic missing'
pass 'historical K&R/C89/C90/C95 Greek source bridge'


set +e
./ellinika-c portability "$ROOT/examples/bits_checked.c" --std c17 > portability-c17.txt
port_rc=$?
set -e
[[ "$port_rc" == 1 ]] || fail 'C23 source portability audit did not report c17 findings'
grep -q 'ELP001' portability-c17.txt || fail 'newer-standard portability finding missing'
set +e
./ellinika-c portability "$ROOT/examples/bits_checked.c" --std c11 > portability-c11.txt
port11_rc=$?
set -e
[[ "$port11_rc" == 1 ]] || fail 'C23 source portability audit did not report c11 findings'
grep -q 'ELP001' portability-c11.txt || fail 'C11 newer-standard portability finding missing'
./ellinika-c φορητότητα --σχήμα > portability.schema.json
python3 -m json.tool portability.schema.json >/dev/null || fail 'embedded portability schema invalid'
./ellinika-c φορητότητα "$ROOT/examples/bits_checked.c" --πρότυπο c23 --json > portability-c23.json || fail 'C23 portability audit unexpectedly failed'
python3 - <<'PYPORT'
import json
x=json.load(open('portability-c23.json',encoding='utf-8'))
assert x['target_standard']=='c23' and x['host_probed'] is True
assert x['issues']==[]
PYPORT
pass 'host-aware source portability audit'

coverage="$(./ellinika-c coverage)"
grep -q 'C23 core keywords         59/59' <<<"$coverage" || fail 'C23 keyword coverage regression'
grep -q 'Conditional keywords      2/2' <<<"$coverage" || fail 'conditional keyword coverage regression'
grep -q 'Preprocessor tokens       21/21' <<<"$coverage" || fail 'preprocessor coverage regression'
grep -q 'C11 evolution changes     15/15' <<<"$coverage" || fail 'C11 evolution coverage regression'
grep -q 'C17 incorporated DRs      54/54' <<<"$coverage" || fail 'C17 DR coverage regression'
grep -q 'C23 evolution changes     54/54' <<<"$coverage" || fail 'C23 evolution coverage regression'
grep -q 'C23 lifecycle             8/8 removed; 9/9 deprecated' <<<"$coverage" || fail 'C23 lifecycle coverage regression'
grep -q 'Headers με λήμματα       31' <<<"$coverage" || fail 'not all C23 headers represented'
grep -q 'ctype.h      14/14' <<<"$coverage" || fail 'ctype.h primary audit regression'
grep -q 'string.h     29/29' <<<"$coverage" || fail 'string.h primary audit regression'
grep -q 'stdio.h      66/66' <<<"$coverage" || fail 'stdio.h primary audit regression'
grep -q 'stdlib.h     56/56' <<<"$coverage" || fail 'stdlib.h primary audit regression'
grep -q 'stdint.h     123/123' <<<"$coverage" || fail 'stdint.h primary audit regression'
grep -q 'inttypes.h   190/190' <<<"$coverage" || fail 'inttypes.h primary audit regression'
grep -q 'time.h       26/26' <<<"$coverage" || fail 'time.h primary audit regression'
grep -q 'uchar.h      12/12' <<<"$coverage" || fail 'uchar.h primary audit regression'
grep -q 'wctype.h     22/22' <<<"$coverage" || fail 'wctype.h primary audit regression'
grep -q 'wchar.h      76/76' <<<"$coverage" || fail 'wchar.h primary audit regression'
grep -q 'float.h      52/52' <<<"$coverage" || fail 'float.h primary audit regression'
grep -q 'fenv.h       35/35' <<<"$coverage" || fail 'fenv.h primary audit regression'
grep -q 'math.h       358/358' <<<"$coverage" || fail 'math.h primary audit regression'
grep -q 'limits.h     34/34' <<<"$coverage" || fail 'limits.h primary audit regression'
grep -q 'stddef.h     9/9' <<<"$coverage" || fail 'stddef.h primary audit regression'
grep -Eq 'assert\.h +2/2' <<<"$coverage" || fail 'assert.h primary audit regression'
grep -Eq 'errno\.h +4/4' <<<"$coverage" || fail 'errno.h primary audit regression'
grep -Eq 'complex\.h +73/73' <<<"$coverage" || fail 'complex.h primary audit regression'
grep -Eq 'locale\.h +10/10' <<<"$coverage" || fail 'locale.h primary audit regression'
grep -Eq 'signal\.h +12/12' <<<"$coverage" || fail 'signal.h primary audit regression'
grep -Eq 'setjmp\.h +4/4' <<<"$coverage" || fail 'setjmp.h primary audit regression'
grep -Eq 'stdarg\.h +6/6' <<<"$coverage" || fail 'stdarg.h primary audit regression'
grep -Eq 'stdatomic\.h +88/88' <<<"$coverage" || fail 'stdatomic.h primary audit regression'
grep -q 'historical C11-C17 ATOMIC_VAR_INIT.*1/1' <<<"$coverage" || fail 'stdatomic historical ATOMIC_VAR_INIT audit regression'
grep -Eq 'threads\.h +42/42' <<<"$coverage" || fail 'threads.h primary audit regression'
grep -Eq 'stdbit\.h +88/88' <<<"$coverage" || fail 'stdbit.h primary audit regression'
grep -q 'C2y draft bit rotations.*12/12' <<<"$coverage" || fail 'draft bit rotations audit regression'
grep -q 'POSIX extension (not ISO C23).*1/1' <<<"$coverage" || fail 'POSIX strnlen audit regression'
grep -Eq 'stdckdint\.h +4/4' <<<"$coverage" || fail 'stdckdint.h primary audit regression'
grep -Eq 'iso646\.h +11/11' <<<"$coverage" || fail 'iso646.h primary audit regression'
grep -Eq 'stdbool\.h +1/1' <<<"$coverage" || fail 'stdbool.h primary audit regression'
grep -Eq 'stdalign\.h +0/0' <<<"$coverage" || fail 'stdalign.h primary audit regression'
grep -Eq 'stdnoreturn\.h +1/1' <<<"$coverage" || fail 'stdnoreturn.h primary audit regression'
grep -Eq 'tgmath\.h +102/102' <<<"$coverage" || fail 'tgmath.h primary audit regression'
grep -q 'optional uppercase binary printf format.*14/14' <<<"$coverage" || fail 'inttypes optional PRIB audit regression'
grep -q 'IEC 60559 BFP opt-in.*15/15' <<<"$coverage" || fail 'math.h conditional IEC audit regression'
grep -q 'legacy C99-C17 bool/true/false macros.*3/3' <<<"$coverage" || fail 'stdbool legacy profile regression'
grep -q 'legacy C11-C17 alignment convenience macros.*4/4' <<<"$coverage" || fail 'stdalign legacy profile regression'
grep -q 'complex generic macros when complex arithmetic is supported.*5/5' <<<"$coverage" || fail 'tgmath complex profile regression'
grep -q 'IEC 60559 decimal floating-point profile.*16/16' <<<"$coverage" || fail 'tgmath decimal profile regression'
header_out="$(./ellinika-c header stdint.h)"
grep -q 'Primary audit: 123/123' <<<"$header_out" || fail 'header CLI stdint audit regression'
header_out="$(./ellinika-c header '<wchar.h>')"
grep -q 'Primary audit: 76/76' <<<"$header_out" || fail 'header CLI angle-bracket parsing regression'
header_out="$(./ellinika-c header float.h)"
grep -q 'Primary audit: 52/52' <<<"$header_out" || fail 'header CLI float audit regression'
./ellinika-c show ελάχιστο_θετικό_μη_μηδενικό_απλής_ακρίβειας | grep 'FLT_TRUE_MIN' >/dev/null || fail 'float.h vocabulary regression'
header_out="$(./ellinika-c header stdbit.h)"
grep -q 'Primary audit: 88/88' <<<"$header_out" || fail 'header CLI stdbit audit regression'
header_out="$(./ellinika-c header stdatomic.h)"
grep -q 'Primary audit: 88/88' <<<"$header_out" || fail 'header CLI stdatomic audit regression'
header_out="$(./ellinika-c header tgmath.h)"
grep -q 'Primary audit: 102/102' <<<"$header_out" || fail 'header CLI tgmath audit regression'
header_out="$(./ellinika-c header stdalign.h)"
grep -q 'Primary audit: 0/0' <<<"$header_out" || fail 'header CLI stdalign audit regression'
./ellinika-c show γενική_πρόσθεση_σε_διπλή | grep 'dadd' >/dev/null || fail 'tgmath dadd vocabulary regression'
./ellinika-c show περιστροφή_μπιτ_αριστερά | grep 'stdc_rotate_left' >/dev/null || fail 'stdbit vocabulary regression'
./ellinika-c show έκδοση_κεφαλίδας_μεταβλητών_ορισμάτων | grep '__STDC_VERSION_STDARG_H__' >/dev/null || fail 'stdarg version macro regression'
./ellinika-c show είναι_ατομικό_χωρίς_κλείδωμα | grep 'atomic_is_lock_free' >/dev/null || fail 'stdatomic vocabulary regression'
./ellinika-c show αρχική_τιμή_ατομικού | grep 'ATOMIC_VAR_INIT' >/dev/null || fail 'historical ATOMIC_VAR_INIT vocabulary regression'
pass 'machine-audited core/header coverage'

# Unicode-aware source linting: clean source, NFC, mixed scripts, confusables,
# bidi controls, invalid UTF-8, and warning exit policy.
./ellinika-c lint --rules | grep 'ELU002' >/dev/null || fail 'lint rule reference missing'
./ellinika-c lint "$ROOT/examples/hello.c" | grep '0 warning' >/dev/null || fail 'clean Greek source did not lint cleanly'
python3 - <<'PYLINT'
from pathlib import Path
Path('lint-findings.c').write_text(
    '#include <ellinika-c/ελληνικά.h>\n'
    'ακέραιος ο\u0301νομα = 1;\n'
    'ακέραιος ονομαx = 2;\n'
    'ακέραιος Ο = 3;\n'
    'ακέραιος O = 4;\n'
    '// bidi \u202e hidden\n', encoding='utf-8')
PYLINT
before_lint_hash="$(sha256sum lint-findings.c | awk '{print $1}')"
if ./ellinika-c lint lint-findings.c >lint-out.txt 2>lint-err.txt; then fail 'lint findings unexpectedly returned success'; fi
after_lint_hash="$(sha256sum lint-findings.c | awk '{print $1}')"
[[ "$before_lint_hash" == "$after_lint_hash" ]] || fail 'lint modified source bytes'
grep -q 'ELU002' lint-err.txt || fail 'NFC lint warning missing'
grep -q 'ELU003' lint-err.txt || fail 'mixed-script lint warning missing'
grep -q 'ELU004' lint-err.txt || fail 'confusable lint warning missing'
grep -q 'ELU005' lint-err.txt || fail 'bidi-control lint error missing'
printf '\xCE\xB1\xFF\n' > invalid-utf8.c
if ./ellinika-c lint invalid-utf8.c >invalid-out.txt 2>invalid-err.txt; then fail 'invalid UTF-8 unexpectedly linted cleanly'; fi
grep -q 'ELU001' invalid-err.txt || fail 'invalid UTF-8 lint error missing'
python3 - <<'PYLINT2'
from pathlib import Path
Path('warning-only.c').write_text('ακέραιος ονομαx = 2;\n',encoding='utf-8')
PYLINT2
./ellinika-c lint warning-only.c --warnings-ok >/dev/null 2>&1 || fail '--warnings-ok did not permit warning-only source'
pass 'Unicode-aware Greek source linting'

# Compiler diagnostics: original compiler stderr must be preserved byte-for-byte,
# followed only by a separate Greek teaching section. Raw mode suppresses help.
./ellinika-c diagnostics --rules | grep 'ELD001' >/dev/null || fail 'diagnostic rule reference missing'
cat > diagnostic-bad.c <<'CDIAG'
int main(void) { return mystery; }
CDIAG
cc -std=c17 -finput-charset=UTF-8 -Wall -Wextra -Wpedantic diagnostic-bad.c -lm -o diagnostic-direct 2>diagnostic-direct.err || true
if ./ellinika-c compile diagnostic-bad.c -o diagnostic-tool >diagnostic-tool.out 2>diagnostic-tool.err; then fail 'invalid diagnostic fixture unexpectedly compiled'; fi
grep -q 'ELD001' diagnostic-tool.err || fail 'undeclared-identifier Greek explanation missing'
python3 - <<'PYDIAG'
from pathlib import Path
direct=Path('diagnostic-direct.err').read_bytes()
tool=Path('diagnostic-tool.err').read_bytes()
marker='\nΕλληνικά-C — ελληνική επεξήγηση'.encode('utf-8')
assert marker in tool, 'teaching marker missing'
raw=tool.split(marker,1)[0]
assert raw == direct, 'compiler stderr changed before teaching section'
PYDIAG
if ./ellinika-c compile diagnostic-bad.c --raw-diagnostics -o diagnostic-raw >diagnostic-raw.out 2>diagnostic-raw.err; then fail 'invalid raw-diagnostic fixture unexpectedly compiled'; fi
cmp -s diagnostic-direct.err diagnostic-raw.err || fail '--raw-diagnostics did not preserve raw compiler stderr'
if grep -q 'ELD001' diagnostic-raw.err; then fail '--raw-diagnostics still appended teaching output'; fi
cat > diagnostic-format.c <<'CFMT'
#include <stdio.h>
int main(void) { printf("%d\n", "x"); return 0; }
CFMT
./ellinika-c compile diagnostic-format.c -o diagnostic-format >diagnostic-format.out 2>diagnostic-format.err || fail 'format-warning fixture failed to compile'
grep -q 'ELD005' diagnostic-format.err || fail 'format mismatch teaching explanation missing'
./ellinika-c diagnostics diagnostic-direct.err | grep 'ELD001' >/dev/null || fail 'diagnostics FILE analysis failed'
cat > diagnostic-local-typo.c <<'CTYPO'
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό)
{
    ακέραιος συνολικό_κόστος = 10;
    εμφάνισε("%d\n", συνολικο_κόστος);
    επέστρεψε 0;
}
CTYPO
if ./ellinika-c compile diagnostic-local-typo.c -o diagnostic-local-typo >diagnostic-local.out 2>diagnostic-local.err; then fail 'local-identifier typo fixture unexpectedly compiled'; fi
grep -q 'ELS001' diagnostic-local.err || fail 'source-local fuzzy identifier rule missing'
grep -q 'συνολικό_κόστος' diagnostic-local.err || fail 'source-local fuzzy identifier suggestion missing'
pass 'compiler diagnostics preserved with Greek teaching layer'

export ELLINIKA_C_DOCS_DIR="$TMP/user-docs"
./ellinika-c docs --schema > community.schema.json
./ellinika-c docs manifest-schema > community-manifest.schema.json
python3 -m json.tool community.schema.json >/dev/null || fail 'community pack schema invalid'
python3 -m json.tool community-manifest.schema.json >/dev/null || fail 'community repository schema invalid'
cat > community-note.json <<'JSONDOC'
{
  "schema": 1,
  "target": "malloc",
  "language": "el",
  "source": "test-local",
  "revision": "1",
  "entries": [{"type":"note","title":"Τοπική δοκιμή","text":"offline note"}]
}
JSONDOC
./ellinika-c τεκμηρίωση εγκατάσταση community-note.json > install-pack.txt
./ellinika-c docs list | grep 'community-note.json' >/dev/null || fail 'local documentation pack install/list regression'
grep -Eq 'SHA-256: [0-9a-f]{64}' install-pack.txt || fail 'local pack hash/provenance missing'
our_hash="$(./ellinika-c docs hash community-note.json | awk '{print $1}')"
python_hash="$(python3 - <<'PYHASH'
import hashlib
print(hashlib.sha256(open('community-note.json','rb').read()).hexdigest())
PYHASH
)"
[[ "$our_hash" == "$python_hash" ]] || fail 'embedded SHA-256 implementation mismatch'
mkdir -p "$ELLINIKA_C_DOCS_DIR/community/packs"
cat > "$ELLINIKA_C_DOCS_DIR/community/packs/community-malloc.json" <<'JSONCOMM'
{
  "schema": 1,
  "target": "malloc",
  "language": "el",
  "source": "test-community",
  "revision": "git-ish-1",
  "entries": [{"type":"tip","title":"Community δοκιμή","text":"verified community note"}]
}
JSONCOMM
./ellinika-c docs rehash "$ELLINIKA_C_DOCS_DIR/community" >/dev/null
./ellinika-c docs verify "$ELLINIKA_C_DOCS_DIR/community" | grep 'VERIFIED' >/dev/null || fail 'community repository integrity verification failed'
printf '\n ' >> "$ELLINIKA_C_DOCS_DIR/community/packs/community-malloc.json"
if ./ellinika-c docs verify "$ELLINIKA_C_DOCS_DIR/community" >/dev/null 2>&1; then fail 'tampered community pack unexpectedly verified'; fi
./ellinika-c docs html-tampered >/dev/null 2>tampered-docs.err
grep -q 'skipped because integrity verification did not pass' tampered-docs.err || fail 'unverified community repository was not refused by renderer'
if grep -q 'test-community' html-tampered/community-data.js; then fail 'tampered community pack leaked into rendered docs'; fi
printf '%s' '{"schema":1,"target":"malloc","language":"el","source":"test-community","revision":"git-ish-1","entries":[{"type":"tip","title":"Community δοκιμή","text":"verified community note"}]}' > "$ELLINIKA_C_DOCS_DIR/community/packs/community-malloc.json"
./ellinika-c docs rehash "$ELLINIKA_C_DOCS_DIR/community" >/dev/null
if [[ ${ELLINIKA_SKIP_SIGNING_TEST:-0} != 1 ]] && command -v git >/dev/null 2>&1 && command -v gpg >/dev/null 2>&1; then
  export GNUPGHOME="$TMP/gnupg-home"
  mkdir -p "$GNUPGHOME" && chmod 700 "$GNUPGHOME"
  gpg --batch --passphrase '' --quick-generate-key 'Ellinika-C Test Publisher <test@ellinika.invalid>' rsa2048 sign 0 >/dev/null 2>&1 || fail 'could not generate test signing key'
  signer_fpr="$(gpg --batch --with-colons --list-secret-keys 2>/dev/null | awk -F: '$1=="fpr"{print $10;exit}')"
  [[ -n "$signer_fpr" ]] || fail 'test signer fingerprint missing'
  git -C "$ELLINIKA_C_DOCS_DIR/community" init -q
  git -C "$ELLINIKA_C_DOCS_DIR/community" config user.name 'Ellinika-C Test Publisher'
  git -C "$ELLINIKA_C_DOCS_DIR/community" config user.email 'test@ellinika.invalid'
  git -C "$ELLINIKA_C_DOCS_DIR/community" config user.signingkey "$signer_fpr"
  git -C "$ELLINIKA_C_DOCS_DIR/community" config gpg.program gpg
  git -C "$ELLINIKA_C_DOCS_DIR/community" add community-manifest.json SHA256SUMS packs
  git -C "$ELLINIKA_C_DOCS_DIR/community" commit -q -S -m 'signed community docs fixture' || fail 'signed community fixture commit failed'
  ./ellinika-c docs trust pin "$signer_fpr" > trust-pin.txt || fail 'could not pin trusted community publisher'
  grep -q 'TRUSTED PIN MATCH' trust-pin.txt || fail 'pinned signer was not authenticated'
  ./ellinika-c docs verify "$ELLINIKA_C_DOCS_DIR/community" | grep 'TRUSTED PIN MATCH' >/dev/null || fail 'trusted signed community repository did not verify'
  ./ellinika-c docs signed-html >/dev/null
  grep -q 'pinned-signer' signed-html/community-data.js || fail 'signed community provenance label missing'
  python3 - <<'PYDIRTY'
from pathlib import Path
p=Path(__import__('os').environ['ELLINIKA_C_DOCS_DIR'])/'community'/'packs'/'community-malloc.json'
s=p.read_text(encoding='utf-8').replace('verified community note','changed after signed commit')
p.write_text(s,encoding='utf-8')
PYDIRTY
  ./ellinika-c docs rehash "$ELLINIKA_C_DOCS_DIR/community" >/dev/null
  if ./ellinika-c docs verify "$ELLINIKA_C_DOCS_DIR/community" >/dev/null 2>&1; then fail 'dirty working tree was accepted under pinned signer trust'; fi
  ./ellinika-c docs signed-dirty-html >/dev/null 2>signed-dirty.err
  grep -q 'pinned publisher signature did not verify' signed-dirty.err || fail 'dirty signed repository was not refused by renderer'
  if grep -q 'test-community' signed-dirty-html/community-data.js; then fail 'dirty content leaked through pinned-signer rendering'; fi
  git -C "$ELLINIKA_C_DOCS_DIR/community" reset -q --hard HEAD
  ./ellinika-c docs verify "$ELLINIKA_C_DOCS_DIR/community" >/dev/null || fail 'signed community repository did not recover after reset'
  git clone -q --bare "$ELLINIKA_C_DOCS_DIR/community" "$TMP/community-origin.git"
  rm -rf "$ELLINIKA_C_DOCS_DIR/community"
  ./ellinika-c docs update "file://$TMP/community-origin.git" >/dev/null 2>&1 || fail 'pre-pinned signed community clone/update failed'
  ./ellinika-c docs verify >/dev/null || fail 'cloned signed community repository did not verify under existing pin'
  ./ellinika-c docs cloned-signed-html >/dev/null
  grep -q 'pinned-signer' cloned-signed-html/community-data.js || fail 'cloned signed repository lost pinned-signer provenance'
  pass 'pinned community publisher signature + signed-tree enforcement'
else
  echo "SKIP  pinned publisher signature test (disabled or missing git/gpg)" >&2
  ./ellinika-c docs trust clear >/dev/null
fi
./ellinika-c docs html >/dev/null
grep -q 'href="manual.css"' html/sources.html || fail 'old layout in exported source register'
for edition in en el; do
    grep -q 'id="platform"' "html/$edition/sources.html" || fail "incomplete $edition source register"
done
./ellinika-c man man >/dev/null
./ellinika-c headers include >/dev/null
./ellinika-c catalog catalog.json >/dev/null
./ellinika-c project project-state >/dev/null
[[ -f html/index.html && -f html/search.js && -f html/search-index.js && -f html/theme.js && -f html/community.js && -f html/community-data.js ]] || fail 'HTML export incomplete'
[[ -f html/learn.html && -f html/examples.html && -f html/transition.html && -f html/history.html && -f html/standards.html && -f html/features.html && -f html/portability.html && -f html/lint.html && -f html/diagnostics.html && -f html/community.html && -f html/editor.html && -f html/project.html && -f html/progress.html && -f html/coverage.html ]] || fail 'teaching/history/features/coverage pages missing'
[[ -f html/headers/stdint.html && -f html/headers/inttypes.html && -f html/headers/wchar.html && -f html/headers/math.html && -f html/headers/limits.html && -f html/headers/stddef.html && -f html/headers/stdatomic.html && -f html/headers/stdbit.html && -f html/headers/stdarg.html && -f html/headers/tgmath.html && -f html/headers/iso646.html && -f html/headers/stdbool.html && -f html/headers/stdalign.html ]] || fail 'per-header manual pages missing'
grep -q 'theme-select' html/reference/malloc.html || fail 'theme selector missing from manual page'
grep -q 'test-local' html/community-data.js || fail 'local community JSON not merged into generated offline docs'
grep -q 'test-community' html/community-data.js || fail 'verified community JSON not merged into generated offline docs'
grep -q 'Community & τοπικές σημειώσεις' html/reference/malloc.html || fail 'community section missing from reference page'
[[ -f man/ellinika-c.1 && -f man/ellinika-c-reference.7 ]] || fail 'man export incomplete'
[[ -f include/ellinika-c/ellinika.h && -f include/ellinika-c/ελληνικά.h ]] || fail 'header export incomplete'
[[ -f project-state/START-HERE.txt && -f project-state/PHILOSOPHY.md && -f project-state/ROADMAP.md && -f project-state/TESTING.md && -f project-state/PROGRESS.md && -f project-state/PLATFORM-STATUS.md ]] || fail 'project continuity export incomplete'
grep -q 'Greek on the surface' project-state/PHILOSOPHY.md || fail 'embedded philosophy content missing'

doctor="$(./ellinika-c doctor)"
expected_entries="$(awk '/embedded entries/{print $4}' <<<"$doctor")"
expected_html="$(sed -n 's/.*embedded (\([0-9][0-9]*\) pages.assets).*/\1/p' <<<"$doctor")"
actual_html="$(find html -type f | wc -l)"
[[ "$actual_html" == "$expected_html" ]] || fail "HTML resource count mismatch: $actual_html != $expected_html"
python3 - "$expected_entries" <<'PY'
import json,sys
x=json.load(open('catalog.json',encoding='utf-8'))
assert x['project']['version']==__import__('os').environ['ELLINIKA_EXPECTED_VERSION']
assert len(x['entries'])==int(sys.argv[1])
assert len({e.get('header') for e in x['entries'] if e.get('header')})==31
PY
grep -q 'ellinika-c editor vim' html/editor.html || fail 'Vim/Neovim manual page missing install command'
pass 'community integrity + binary-generated HTML/man/headers/catalog' 

cat > bridge.c <<'C'
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό)
{
    /* αν και εμφάνισε εδώ είναι σχόλιο και δεν πρέπει να μεταφραστούν */
    σταθερός χαρακτήρας *κείμενο = "αν εμφάνισε";
    int n = atoi("7");
    αν (n == 7) εμφάνισε("%s %d\n", κείμενο, n);
    επέστρεψε 0;
}
C
./ellinika-c explain bridge.c > explain.txt
grep -q 'ακέραιος.*int' explain.txt || fail 'explain did not find Greek type alias'
grep -q 'εμφάνισε.*printf' explain.txt || fail 'explain did not find printf alias'
./ellinika-c translate bridge.c -o bridge-conventional.c >/dev/null
grep -q '#include <stdio.h>' bridge-conventional.c || fail 'translate did not infer stdio.h'
grep -q '#include <stdlib.h>' bridge-conventional.c || fail 'translate did not infer stdlib.h from ordinary atoi spelling'
grep -q 'int main(void)' bridge-conventional.c || fail 'translate did not map core vocabulary'
grep -q '"αν εμφάνισε"' bridge-conventional.c || fail 'translate altered a string literal'
grep -q 'αν και εμφάνισε εδώ είναι σχόλιο' bridge-conventional.c || fail 'translate altered a comment'
if grep -q 'ellinika-c/ελληνικά.h' bridge-conventional.c; then fail 'translate retained Ελληνικά-C shim include'; fi
sed 's#<ellinika-c/ελληνικά.h>#"ελληνικά.h"#' bridge.c > bridge-local.c
./ellinika-c translate bridge-local.c -o bridge-local-out.c >/dev/null
if grep -q 'ελληνικά.h' bridge-local-out.c; then fail 'translate retained local Ελληνικά-C shim include'; fi
cc -std=c17 -Wall -Wextra -Wpedantic bridge-conventional.c -o bridge-conventional
[[ "$(./bridge-conventional)" == 'αν εμφάνισε 7' ]] || fail 'translated conventional C output mismatch'
pass 'translate/explain bridge to conventional C'

cp "$ROOT/examples/fixed_integers.c" fixed-greek.c
./ellinika-c translate fixed-greek.c -o fixed-conventional.c >/dev/null
grep -q '#include <stdint.h>' fixed-conventional.c || fail 'fixed integer translation missed stdint.h'
grep -q '#include <inttypes.h>' fixed-conventional.c || fail 'fixed integer translation missed inttypes.h'
grep -q 'PRId64' fixed-conventional.c || fail 'fixed integer format macro not translated'
cc -std=c17 -Wall -Wextra -Wpedantic fixed-conventional.c -o fixed-conventional
./fixed-conventional >/dev/null
pass 'fixed-width integer bridge to conventional C'

cp "$ROOT/examples/euler1.c" .
./ellinika-c compile euler1.c -o euler1 >/dev/null
[[ "$(./euler1)" == '233168' ]] || fail 'Euler #1 output mismatch'
pass 'standalone C17 compile helper'

# Compiler-driver pass-through: Ελληνικά-C owns only its documented long options.
# Unknown/native arguments must reach the host compiler unchanged and in order.
mkdir -p external-include
cat > external-include/external_value.h <<'CHEADER'
#define EXTERNAL_HEADER_VALUE 40
CHEADER
cat > compiler-pass-through.c <<'CPASS'
#include <ellinika-c/ελληνικά.h>
#include <external_value.h>
ακέραιος κύρια(κενό)
{
    εμφάνισε("%d\n", EXTERNAL_HEADER_VALUE + EXTRA_VALUE);
    επέστρεψε 0;
}
CPASS
./ellinika-c compile compiler-pass-through.c -I external-include -DEXTRA_VALUE=2 -o compiler-pass-through >/dev/null
[[ "$(./compiler-pass-through)" == '42' ]] || fail 'native -I/-D compiler pass-through failed'
./ellinika-c compile compiler-pass-through.c --raw-diagnostics -- -I external-include -DEXTRA_VALUE=3 -o compiler-pass-through-explicit >/dev/null
[[ "$(./compiler-pass-through-explicit)" == '43' ]] || fail 'explicit -- compiler pass-through failed'
./ellinika-c preprocess compiler-pass-through.c -I external-include -DEXTRA_VALUE=4 > compiler-pass-through.i
grep -q '40 + 4' compiler-pass-through.i || fail 'preprocess native argument pass-through failed'

cat > capture-compiler-args.c <<'CCAP'
int main(void){return 0;}
CCAP
cat > fake-cc <<'FAKECC'
#!/usr/bin/env sh
printf '%s\n' "$@" > "$ELLINIKA_CAPTURE_ARGS"
exit 0
FAKECC
chmod +x fake-cc
ELLINIKA_CAPTURE_ARGS=compiler-argv.txt CC="$PWD/fake-cc" ./ellinika-c compile capture-compiler-args.c --std c23 --raw-diagnostics --output wrapper-output -I first -DVALUE=1 -- --raw-diagnostics -L second -lthing >/dev/null
python3 - <<'PYCAPTURE'
args=open('compiler-argv.txt',encoding='utf-8').read().splitlines()
assert '-std=c23' in args
assert '--output' not in args and '--std' not in args
assert args.count('--raw-diagnostics') == 1  # only the copy after explicit -- survives
wanted=['-I','first','-DVALUE=1','--raw-diagnostics','-L','second','-lthing']
pos=[args.index(x) for x in wanted]
assert pos == list(range(pos[0],pos[0]+len(wanted))), (args,pos)
assert args[-1] == '-lm'
PYCAPTURE
pass 'ordered native compiler/preprocessor argument pass-through'

cat > c23.c <<'C23'
#include <ellinika-c/ελληνικά.h>
ακέραιος κύρια(κενό)
{
    bool ναι = true;
    αν (ναι)
        εμφάνισε("c23-ok\n");
    επέστρεψε 0;
}
C23
./ellinika-c compile c23.c --std c23 -o c23 >/dev/null
[[ "$(./c23)" == 'c23-ok' ]] || fail 'C23 compile mode failed'
pass 'C23 compile helper'
./ellinika-c μεταγλώττιση c23.c --πρότυπο c23 --έξοδος c23-greek >/dev/null
[[ "$(./c23-greek)" == 'c23-ok' ]] || fail 'Greek compile command/long options failed'
pass 'Greek compile command and options'

cp "$ROOT/examples/bits_checked.c" bits_checked.c
./ellinika-c compile bits_checked.c --std c23 -o bits_checked >/dev/null
bits_output="$(./bits_checked)"
grep -q 'ones = 4' <<<"$bits_output" || fail 'C23 stdbit example failed'
grep -q '20 + 22 = 42, overflow = 0' <<<"$bits_output" || fail 'C23 stdckdint example failed'
pass 'C23 stdbit/stdckdint example'

cp "$ROOT/examples/type_generic_math.c" type_generic_math.c
./ellinika-c compile type_generic_math.c -o type_generic_math >/dev/null
[[ "$(./type_generic_math)" == '3.0 4.0 5.0 | types=1,1' ]] || fail 'tgmath type-generic selection example failed'
pass 'tgmath type-generic selection example'

compilers=(gcc)
if [[ ${ELLINIKA_TEST_CLANG:-0} == 1 ]]; then compilers+=(clang); fi
for cc in "${compilers[@]}"; do
  if command -v "$cc" >/dev/null 2>&1; then
    for src in "$ROOT"/examples/*.c; do
      base="$(basename "${src%.c}")-$cc"
      lint_example="$(./ellinika-c lint "$src" 2>&1)" || fail "lint regression in $(basename "$src")"
      grep -q '0 warning' <<<"$lint_example" || fail "Unicode lint warning in bundled example $(basename "$src")"
      cp "$src" "$TMP/current.c"
      std=c17
      [[ "$(basename "$src")" == "bits_checked.c" || "$(basename "$src")" == "shorthand.c" ]] && std=c23
      CC="$cc" ./ellinika-c compile current.c --std "$std" -o "$base" >/dev/null
      ./"$base" >/dev/null
    done
    pass "all examples with $cc"
  fi
done

printf '\nAll executed Ελληνικά-C self-contained-binary tests passed.\n'
