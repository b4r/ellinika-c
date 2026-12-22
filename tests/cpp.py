"""Check the exact examples embedded in the binary and the two isolated vocabularies."""
from html import unescape
from concurrent.futures import ThreadPoolExecutor
from itertools import product
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from cpp_vocabulary import entries, member_path, headers_for
from cpp_coverage import c_counterparts, INVENTORIES
from manual_model import slug
from vocabulary import spellings
from cpp_manual import LESSONS
from cpp_headers import METHOD_GUIDES

binary = Path(sys.argv[1]).resolve()
cxx = os.environ.get('CXX') or next((x for x in ('c++', 'g++', 'clang++', 'cl') if shutil.which(x)), None)
if not cxx and '--optional' in sys.argv:
    print('SKIP  No C++ compiler found')
    sys.exit(0)
if not cxx or not shutil.which(cxx):
    sys.exit('Set CXX to an installed C++ compiler')
env = dict(os.environ, CXX=shutil.which(cxx), CC='unavailable-c-compiler')
msvc = Path(cxx).stem.lower() in ('cl', 'clang-cl')
exe = 'program.exe' if os.name == 'nt' else 'program'


def run(*args, fail=False, environment=env, stdin=None, stderr=None):
    result = subprocess.run(args, cwd=work, capture_output=True, encoding='utf-8',
                            input=stdin, errors='replace', env=environment, timeout=90)
    if bool(result.returncode) != fail:
        raise AssertionError((args, result.returncode, result.stdout[-500:], result.stderr[-1000:]))
    if stderr is not None:
        assert result.stderr == stderr, (args, result.stderr, stderr)
    return result.stderr if fail else result.stdout


def text(s):
    return unescape(re.sub('<[^>]*>', '', s))


def examples(lang):
    page = (work/'manual'/lang/'cpp.html').read_text(encoding='utf-8')
    for slug, expected, *_ in LESSONS:
        segment = page.split(f'<section id="{slug}">', 1)[1].split('</section>', 1)[0]
        greek, plain = map(text, re.findall('<pre class="code"><code>(.*?)</code></pre>', segment, re.S))
        output = text(re.search('<pre class="output">(.*?)</pre>', segment, re.S)[1])
        assert output == expected
        assert greek == (root/'examples'/f'cpp-{slug}.cpp').read_text(encoding='utf-8')
        assert 'ellinika-c/' not in plain
        yield greek, plain, output


def reference_programs(lang, catalog, aliases):
    programs = {}
    ns = catalog['cpp']['namespace']
    for member in aliases:
        page = (work/'manual'/lang/member_path(member)).read_text(encoding='utf-8')
        if member.get('header'):
            for prefix, name in product(spellings(ns), spellings(member)):
                assert f'>{prefix}::{name}</code>' in page
        else:
            for name in spellings(member):
                assert f'>{name}</code>' in page
        example_id = member['example_id']
        meta = catalog['cpp']['examples'][example_id]
        mode = meta.get('standard', 'C++17')
        assert mode in page and '--std ' + mode.lower() in page
        segment = page.split('<section id="example">', 1)[1].split('</section>', 1)[0]
        greek, plain = map(text, re.findall('<pre class="code"><code>(.*?)</code></pre>', segment, re.S))
        outputs = list(map(text, re.findall('<pre class="output">(.*?)</pre>', segment, re.S)))
        assert outputs == [v for v in (meta['stdin'], meta['expected'], meta.get('stderr')) if v]
        assert greek == (root/'examples'/f'cpp-lib-{example_id}.cpp').read_text(encoding='utf-8')
        assert member['c'] in plain and 'ellinika-c/' not in plain
        if member.get('header') in {'algorithm','numeric','bit','cstdint','numbers'} or member.get('also_in'):
            assert member.get('call'), member['c']
            if member['header'] not in {'numbers','cstdint'}:
                assert member.get('result_'+lang), member['c']
        if member.get('call'):
            usage = text(page.split('<section id="use">',1)[1].split('<code>',1)[1].split('</code>',1)[0])
            assert usage == member['call'] and usage in plain and member['c'] in usage, member['c']
        if member.get('result_en') or member.get('result_el'):
            result = text(page.split('<section id="result">',1)[1].split('</section>',1)[0])
            assert member['result_'+lang].replace('`','') in result, (member['c'],lang)

        for long, short in re.findall('data-long="(.*?)" data-short="(.*?)"', segment):
            assert (long, short) in {(e['greek'], e['short']) for e in aliases if e.get('header')}
        assert programs.setdefault(example_id, (greek, plain)) == (greek, plain)
    for header, guide in catalog['cpp']['headers'].items():
        page = (work/'manual'/lang/'cpp-headers'/(header+'.html')).read_text(encoding='utf-8')
        assert 'id="practice"' in page and guide['intro_'+lang] in text(page)
        for demo in METHOD_GUIDES.get(header, ()):
            assert f'href="../cpp-members.html#demo-{demo}"' in page
        if header in INVENTORIES:
            for e in aliases:
                if header in headers_for(e):
                    assert f'href="../{member_path(e)}"' in page, e['c']
        segment = page.split('<section id="example">', 1)[1].split('</section>', 1)[0]
        greek, plain = map(text, re.findall('<pre class="code"><code>(.*?)</code></pre>', segment, re.S))
        key = guide['example_id']
        assert greek == (root/'examples'/f'cpp-lib-{key}.cpp').read_text(encoding='utf-8')
        assert '#include <'+header+'>' in plain, header
        assert programs.setdefault(key, (greek,plain)) == (greek,plain)
    assert programs.keys() == catalog['cpp']['examples'].keys()
    links = c_counterparts(catalog)
    assert len(links) == 471 and {'truncl','fopen','size_t','remove','uint_fast32_t'} <= links.keys()
    for c, cpp in links.values():
        native_path = 'reference/'+slug(c)
        library_path = member_path(cpp)
        native = (work/'manual'/lang/native_path).read_text(encoding='utf-8')
        library = (work/'manual'/lang/library_path).read_text(encoding='utf-8')
        assert f'href="../{library_path}"' in native and ns['short']+'::'+cpp['short'] in native
        assert f'href="../{native_path}"' in library
    methods = (work/'manual'/lang/'cpp-members.html').read_text(encoding='utf-8')
    for m in catalog['cpp']['members']:
        row = methods.split(f'<tr id="member-{m["c"]}">',1)[1].split('</tr>',1)[0]
        assert f'href="#demo-{m["example_id"]}"' in row
        assert catalog['cpp']['member_examples'][m['example_id']]['standard'] in row
    tasks = methods.split('<section id="tasks">',1)[1].split('</section>',1)[0]
    for key, meta in catalog['cpp']['member_examples'].items():
        assert tasks.count(f'href="#demo-{key}"') == 1
        segment = methods.split(f'<section id="demo-{key}">',1)[1].split('</section>',1)[0]
        greek, plain, command = map(text,re.findall('<pre class="code"><code>(.*?)</code></pre>',segment,re.S))
        assert f'cpp-method-{key}.cpp --std {meta["standard"].lower()}' in command
        name = next(m['c'] for m in catalog['cpp']['members'] if m['example_id']==key)
        assert greek == run(binary,'cpp','.'+name,'--example')
        assert plain == run(binary,'cpp','.'+name,'--example=en')
        assert text(re.search('<pre class="output">(.*?)</pre>',segment,re.S)[1]) == meta['expected']
        assert meta['title_'+lang] in text(segment)
    return programs


def example_variants(greek, plain, stem="original"):
    yield greek
    yield plain
    if '--translations' not in sys.argv:
        return
    original = work/(stem+'.cpp')
    for source, flags in [(greek, ('--to', 'english')), (plain, ('--full',)), (plain, ('--short',))]:
        original.write_text(source, encoding='utf-8')
        generated = run(binary, 'translate', original, *flags)
        assert ('ellinika-c/' in generated) == (source == plain)
        yield generated


with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    run(binary, 'docs', 'manual')
    programs = list(examples('en'))
    assert programs == list(examples('el'))
    for greek, plain, expected in programs:
        for code in example_variants(greek, plain):
            (work/'example.cpp').write_text(code, encoding='utf-8')
            run(binary, 'compile', 'example.cpp', '-o', exe)
            assert run(work/exe) == expected
    run(binary, 'headers', 'headers')
    catalog = json.loads((root/'docs/catalog.json').read_text(encoding='utf-8'))
    aliases = entries(catalog)
    names = {name:e['c'] for e in aliases for name in spellings(e)}
    header = (work/'headers/ellinika-c/ellinika.hpp').read_text(encoding='utf-8')
    assert dict(re.findall(r'^#define (\w+) (.+)$', header, re.M)) == names
    assert len(run(binary, 'cpp').splitlines()) == len(aliases)+1
    for name in ('διάνυσμα', 'ΔΙΑΝ', 'std::vector', 'τυπ::διάνυσμα', 'ΤΥΠ::ΔΙΑΝ', 'τυπική_βιβλιοθήκη::vector'):
        for command in ('συνσυν', 'show', 'search'):
            assert 'διάνυσμα / διάν -> std::vector  [C++] <vector>' in run(binary, command, name)
    assert 'τυπική_βιβλιοθήκη / τυπ -> std' in run(binary, 'cpp', 'τυπ')
    run(binary, 'cpp', 'τυπ::ακ', fail=True)
    run(binary, 'cpp', 'absent', fail=True)
    run(binary, 'cpp', 'τυπ::std::cout', fail=True)
    # The wrapper must preserve both qualified and unqualified names. It must
    # not import standard-library identifiers into the global namespace.
    namespaced = '''#include <type_traits>
#include <vector>
#include <iostream>
#include <ellinika-c/ελληνικά.hpp>
#ifdef δ64
#error Decimal floating constants must stay in C.
#endif
struct vector {};
static_assert(std::is_same_v<τυπ::διάνυσμα<int>, std::vector<int>>);
static_assert(std::is_same_v<τυπική_βιβλιοθήκη::διάν<ακ>, διάνυσμα<int>>);
static_assert(std::is_same_v<τυπ::vector<int>, std::vector<int>>);
static_assert(δεκαεξαδικό(0ab3) == 0x0ab3);
static_assert(δυαδικό(101010) == οκταδικό(52));
int main() {
    vector v{};
    (void)v;
    auto &actual = τυπική_βιβλιοθήκη::έξ_κ;
    return &actual != &std::cout || &actual != &τυπ::έξ_κ || &actual != &ροή_εξόδου;
}
'''
    (work/'namespace.cpp').write_text(namespaced, encoding='utf-8')
    run(binary, 'compile', 'namespace.cpp', '-o', exe)
    run(work/exe)
    # Exercise every library spelling through both Greek namespace forms.
    members = [e for e in aliases if e.get('header')]
    prefixes = list(spellings(catalog['cpp']['namespace']))
    for e in members:
        forms = {a+'::'+b for a, b in product(prefixes, spellings(e))}
        assert len(forms) == 4
        for form in forms:
            output = run(binary, 'cpp', form).splitlines()
            assert e['c'] + '  [C++]' in output[0]
            assert {line.strip() for line in output[1:]} == forms
    library = reference_programs('en', catalog, aliases)
    assert library == reference_programs('el', catalog, aliases)
    modes = ('c++17', 'c++20', 'c++23')
    skipped = set()
    def check_pair(item):
        key, pair = item
        meta = catalog['cpp']['examples'][key]
        mode = meta.get('standard', 'C++17').lower()
        # Check declarations independently of the example. Older libstdc++
        # versions omit some precision suffixes from std (GCC PR 79700).
        # Only the optional host suite may skip missing <cmath> declarations.
        if not msvc and '--require-all' not in sys.argv:
            check = [e for e in members if e['example_id']==key and
                     (mode=='c++23' or e['header']=='stdfloat' or
                      ('--optional' in sys.argv and e['header'] in ('cmath','cuchar')))]
            if check or ('--optional' in sys.argv and mode!='c++17'):
                includes = {e['header'] for e in check}
                if any(e['c']=='std::ranges::iota' for e in check):
                    includes.add('algorithm')
                probe = ''.join('#include <'+h+'>\n' for h in sorted(includes))
                probe += ''.join('namespace p%d { using %s; }\n' % (i,e['c'])
                                 for i,e in enumerate(check))
                result = subprocess.run([env['CXX'], '-std='+mode, '-x', 'c++', '-fsyntax-only', '-'],
                                        input=probe, text=True, capture_output=True)
                if result.returncode:
                    print('SKIP  Host lacks support for', key, mode, flush=True)
                    return key
        path = work/(key+'-test.cpp')
        target = work/(key+'-'+exe)
        for code in example_variants(*pair, stem=key+'-original'):
            path.write_text(code, encoding='utf-8')
            run(binary, 'compile', path, '--std', mode, '-o', target)
            assert run(target, stdin=meta['stdin'], stderr=meta.get('stderr', '')) == meta['expected'], key
            if key in ('streams', 'wide'):
                run(target, stdin='bad\n', fail=True, stderr='Invalid input\n')
    with ThreadPoolExecutor(max_workers=int(os.environ.get('ELLINIKA_TEST_JOBS','2'))) as pool:
        skipped.update(k for k in pool.map(check_pair, library.items()) if k)
    for mode in modes:
        group = [e for e in members if e.get('standard','C++17').lower() == mode
                 and e['example_id'] not in skipped]
        if not group:
            continue
        headers = ''.join('#include <'+h+'>\n' for h in sorted({e['header'] for e in group}))
        blocks = []
        for i, (ns, key) in enumerate(product(prefixes, ('greek', 'short'))):
            # Different nested namespaces can share a final identifier.
            declarations = ''.join(f'namespace name{j} {{ using {ns}::{e[key]}; }}\n'
                                   for j,e in enumerate(group))
            blocks.append(f'namespace check{i} {{\n' + declarations + '}\n')
        (work/'members.cpp').write_text(headers + '#include <ellinika-c/ellinika.hpp>\n' +
            ''.join(blocks) + 'int main() {}\n', encoding='utf-8')
        run(binary, 'compile', 'members.cpp', '--std', mode, '-o', exe)
        run(work/exe)
    source = '#include <ellinika-c/ellinika.hpp>\nακ κύρια() { επέστρεψε 0; }\n'
    for suffix in ('.cc', '.cxx', '.C', '.cpp'):
        file = 'sample' + suffix
        (work/file).write_text(source, encoding='utf-8')
        expanded = run(binary, 'preprocess', file)
        assert not expanded.startswith('+') and 'int main()' in expanded
        for cmd in ('explain', 'lint', 'portability'):
            run(binary, cmd, file)
    for std in ('c17', 'c++11', 'c++26'):
        assert 'C++' in run(binary, 'compile', file, '--std', std, fail=True)
    assert 'CXX' in run(binary, 'compile', file, fail=True, environment=dict(env, CXX='missing-cxx-tool'))
    # A C++ profile must override the suffix and link the appropriate runtime.
    for std, minimum in [('c++17', 201703), ('c++20', 202002), ('c++23', 202100)]:
        check = f'#if defined(_MSVC_LANG)\n#define LEVEL _MSVC_LANG\n#else\n#define LEVEL __cplusplus\n#endif\nstatic_assert(LEVEL >= {minimum}L);\n'
        (work/'explicit.c').write_text(check + programs[2][0], encoding='utf-8')
        if std != 'c++17' and '--optional' in sys.argv and not msvc:
            probe = subprocess.run([env['CXX'], '-std='+std, '-x', 'c++', '-fsyntax-only', '-'],
                                   input=check, text=True, capture_output=True)
            if probe.returncode:
                print('SKIP  Host lacks', std)
                continue
        run(binary, 'μεταγλώττιση', 'explicit.c', '--πρότυπο='+std, '--output', exe)
        assert run(work/exe) == '12\n'
        if not msvc:
            spellings_src = '#include <ellinika-c/ellinika.hpp>\nELLINIKA_TEST_START\n' + '\n'.join(names) + '\n'
            (work/'aliases.cpp').write_text(spellings_src, encoding='utf-8')
            expanded = run(binary, 'preprocess', 'aliases.cpp', '--std', std, '-P')
            expected = [e['c'] if e.get('standard','C++17').lower() <= std else name
                        for e in aliases for name in spellings(e)]
            # GCC may print inactive Greek identifiers as universal character names.
            actual = expanded.rsplit('ELLINIKA_TEST_START', 1)[1]
            actual = re.sub(r'\\(?:u[0-9a-fA-F]{4}|U[0-9a-fA-F]{8})',
                            lambda m: chr(int(m.group()[2:], 16)), actual)
            assert actual.split() == expected, std
    if not msvc:
        run(env['CXX'], '-std=c++17', '-Iheaders', 'sample.cpp', '-o', exe)
        run(work/exe)
        run(env['CXX'], '-std=c++14', '-Iheaders', 'sample.cpp', '-o', exe, fail=True)
        run(binary, 'compile', 'sample.cpp', '--', '-Werror', '-Wall')
        run(work/('sample.exe' if os.name == 'nt' else 'sample'))
    print(f'PASS  C++ compiler, profiles, exported headers, {len(names)} macro spellings, {len(members)} namespace lookups and {len(programs)+len(library)-len(skipped)} bilingual example pairs')
    if '--translations' in sys.argv:
        print(f'PASS  {3*(len(programs)+len(library)-len(skipped))} generated C++ programs, both translation directions')
