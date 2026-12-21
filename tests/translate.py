"""Translation must work outside the checkout with only the native binary."""
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from cpp_vocabulary import entries

tool = Path(sys.argv[1]).resolve()
catalog = json.loads((root/'docs/catalog.json').read_text(encoding='utf-8'))
cxx = os.environ.get('CXX') or next((x for x in ('g++', 'c++', 'clang++', 'cl') if shutil.which(x)), None)


def run(*args, fail=False):
    result = subprocess.run(args, cwd=work, capture_output=True, encoding='utf-8', timeout=60)
    if bool(result.returncode) != fail:
        raise AssertionError((args, result.returncode, result.stderr[-1000:]))
    return result.stdout


def sample(name, text):
    f = work/name
    f.write_bytes(text.encode())
    return f


def translate(*args, **kw):
    return run(tool, 'translate', *args, **kw)


def execute(path):
    exe = work/('demo.exe' if os.name == 'nt' else 'demo')
    run(tool, 'compile', path, '-o', exe)
    return run(exe)


def check_names(ext, aliases):
    # This tests every translatable identifier. Operator punctuation stays
    # native, including pointer/reference &, to avoid changing token boundaries.
    rows = [r for r in aliases if r.get('aliasable', True) and r['c'].split('::')[-1].isidentifier()]
    text = ''.join(r['c']+'\n' for r in rows)
    f = sample('names'+ext, text)
    for style in ('greek', 'short'):
        def name(entry):
            return entry.get(style) or entry['greek']
        prefix = name(catalog['cpp']['namespace'])+'::'
        expected = ''.join((prefix if '::' in r['c'] else '')+name(r)+'\n' for r in rows)
        result = translate(f, '--short' if style == 'short' else '--full')
        assert result.partition('\n')[2] == expected
        assert translate(sample('out'+ext, result)).endswith(text)
    print(f'PASS  {len(rows)} {ext} names in full and short forms')


with tempfile.TemporaryDirectory(prefix='ellinika translate ') as temp:
    work = Path(temp)
    help_text = run(tool)
    assert help_text == run(tool, '--help') == run(tool, 'βοήθεια')
    assert help_text.count('coverage | κάλυψη') == 1
    assert max(map(len, help_text.splitlines())) <= 80
    for cmd in ('compile', 'preprocess', 'translate', 'explain', 'lint', 'portability'):
        row = next(s for s in help_text.splitlines() if s.startswith('  '+cmd+' |'))
        assert row.index('FILE') == 34, row
    assert '--to greek|english' in translate('--help')
    check_names('.c', catalog['entries'])
    check_names('.cpp', entries(catalog))

    c = sample('ordinary.c', r'''/* int printf κύρια and #include <ellinika-c/ελληνικά.h> */
#define LIMIT 42
#define EXAMPLE(x) \
    ((int)(x))
#include <stdio.h>
#include <inttypes.h>
int main(void) {
    // int printf κύρια
    const char *my_printf = "int \"printf\" κύρια";
    int n = 'a';
    uint64_t value = EXAMPLE(LIMIT);
    printf("%s %" PRIu64 "\n", my_printf, value);
    return n != 'a';
}
''')
    source = c.read_text()
    expected = 'int "printf" κύρια 42\n'
    assert execute(c) == expected
    greek = sample('long.c', translate(c))
    text = greek.read_text()
    assert 'ακέραιος κύρια(κενό)' in text and 'εμφάνισε(' in text
    assert 'my_printf' in text and '((int)(x))' in text
    assert text.startswith(source.partition('int main')[0])
    assert text.count('ellinika_translate.h') == 1 and execute(greek) == expected
    assert translate(greek) == source
    assert translate(greek, '--to=greek') == text
    run(tool, 'μετάφρασε', '--προς=ελληνικά', c, '--σύντομα', '--έξοδος=short.c')
    short = work/'short.c'
    assert 'ακ κύρια(κενό)' in short.read_text() and execute(short) == expected
    assert run(tool, 'μετάφρασε', short, '--προς', 'αγγλικά', '-o', '-') == source
    assert translate(c, '--to', 'english') == source
    assert translate(c, '--to', 'el') == text
    assert translate(short, '--to', 'en') == source
    assert translate(c, '--to-greek') == text
    assert translate(short, '--to-english') == source
    # An include-looking line inside a multi-line comment must survive.
    mixed = sample('mixed.c', '/*\n#include <ελληνικά.h>\n*/\n#include "ellinika-c/local.h"\n'
                   '# include "ελληνικά.h" // keep\n#define ADD(x) ((ακ)(x)+1)\n'
                   'int κύρια(void) { επέστρεψε ADD(0); }\n')
    plain = translate(mixed)
    assert '/*\n#include <ελληνικά.h>\n*/' in plain and '"ellinika-c/local.h"' in plain
    assert '// keep' in plain and '#define ADD(x) ((int)(x)+1)' in plain
    assert 'int main(void) { return ADD(0); }' in plain
    assert 'ακέραιος κύρια(κενό)' in translate(mixed, '--to', 'greek')
    assert 'int main' in translate(sample('bare.c', 'ακ κύρια(κενό) { επέστρεψε 0; }'))
    assert translate(sample('legacy.c', 'bits_ανά_χαρακτήρα\n')).endswith('CHAR_BIT\n')
    bom = sample('bom.c', '\ufeff#if 0\r\nint f;\r\n#endif\r\nint main(void) {}\r\n')
    translate(bom, '-o', 'bom-el.c')
    assert (work/'bom-el.c').read_bytes().startswith(b'\xef\xbb\xbf#include <ellinika-c/ellinika_translate.h>\r\n#if')
    translate('bom-el.c', '-o', 'bom-en.c')
    assert (work/'bom-en.c').read_bytes() == bom.read_bytes()

    # A wrapper must retain its include position, even after a second
    # vocabulary header is added by a mixed-language translation.
    wrapped = sample('wrapped.c', '#define ENABLED 1\n#if ENABLED\n'
                     '# include "ellinika-c/ellinika_stdio.h" // keep\n#endif\n'
                     'int main(void){return putchar(65)==EOF;}\n')
    compact = sample('compact.c', translate(wrapped, '--short'))
    restored = sample('restored.c', translate(compact))
    assert '#if ENABLED\n# include <stdio.h> // keep\n#endif' in restored.read_text()
    assert restored.read_text().count('<stdio.h>') == 1
    assert execute(wrapped) == execute(compact) == execute(restored) == 'A'
    tricky = sample('comment.c', '#/* keep A */include /* keep B */ <ellinika-c/ellinika_language.h>\n'
                    '#include /* keep C */ \\\n"ellinika-c/ellinika_stdio.h"\n'
                    'ακ κύρια(κενό) { εμφ("ok"); }\n')
    cleaned = translate(tricky)
    assert 'ellinika-c/' not in cleaned and '<stdio.h>' in cleaned
    assert all(f'/* keep {c} */' in cleaned for c in 'ABC')
    assert execute(sample('cleaned.c',cleaned)) == 'ok'
    grouped = sample('types.c', '#include <ellinika-c/ellinika_types.h>\n'
                     '#include <ellinika-c/ellinika_diag.h>\nint main(void) {}\n')
    assert all('#include <'+h+'>' in translate(grouped) for h in
               ['stdint.h','stddef.h','assert.h','errno.h'])
    existing = sample('words.c', '#include <ellinika-c/ελληνικά.h>\n'
                      'ακέραιος κύρια(κενό){ εμφάνισε("ακέραιος"); επέστρεψε δεκαεξαδικό(00); }\n')
    abbreviated = sample('brief.c', translate(existing, '--short'))
    assert 'ακ κύρια(κενό){ εμφ("ακέραιος"); επίστ β16(00); }' in abbreviated.read_text()
    assert translate(abbreviated, '--full') == existing.read_text()
    assert execute(abbreviated) == 'ακέραιος'
    assert 'δ64(1.00)' in translate(sample('decimal.c','δεκαδική_σταθερά64(1.00)'), '--short')
    assert 'δεκαδική_σταθερά64(1.00)' in translate(sample('decimal.c','δ64(1.00)'), '--full')
    assert 'μπιτ_ανά_χαρακτήρα' in translate('legacy.c','--full')

    for args in [(), (c,'--to'), (c,'-o'), (c,'--bad'), (c,'--to','other'), (c,'--short','--full'),
                 (c,'--short','--to','en'), (c,c), (c,'-o',c), (c,'--output='), ('missing.c',)]:
        translate(*args, fail=True)
    if os.name != 'nt':
        os.link(c, work/'link.c')
        translate(c, '-o', 'link.c', fail=True)
        (work/'symlink.c').symlink_to(c)
        translate(c, '-o', 'symlink.c', fail=True)
    assert c.read_text() == source
    print('PASS  CLI alignment, C programs, directives, strings, BOM, CRLF and file safety')

    cpp = sample('ordinary.cpp', r'''#include <iostream>
#include <vector>
int main() {
    const char *label = R"tag(std::cout "int"
#include <ellinika-c/ελληνικά.hpp>
τυπ::έξ_κ)tag";
    int vector = 1'000;
    std::vector<int> values{vector, 2};
    std /* keep */ :: cout << label << " " << values[0] + values[1] << '\n';
}
''')
    full = translate(cpp)
    assert 'τυπική_βιβλιοθήκη::διάνυσμα<ακέραιος>' in full
    assert 'τυπική_βιβλιοθήκη /* keep */ :: ροή_εξόδου' in full
    assert 'vector = 1\'000' in full
    assert cpp.read_text().split('R"')[1].split(')tag"')[0] in full
    for ext in ('.cc','.cxx','.C','.hpp','.hh','.hxx','.H'):
        assert translate(sample('example'+ext, cpp.read_text())) == full
    outputs = [cpp]
    for flag in ('--full', '--short'):
        path = sample(flag[2:]+'.cpp', translate(cpp, flag))
        back = translate(path)
        assert back == cpp.read_text() and 'std::std::' not in back
        outputs.extend([path, sample('back-'+path.name, back)])
    mixed_cpp = root/'examples/cpp-mixed.cpp'
    compact_cpp = sample('compact.cpp', translate(mixed_cpp,'--short'))
    assert compact_cpp.read_text().count('τυπ::έξ_κ') == 4
    expanded_cpp = sample('expanded.cpp', translate(compact_cpp,'--full'))
    assert expanded_cpp.read_text().count('τυπική_βιβλιοθήκη::ροή_εξόδου') == 4
    assert translate(expanded_cpp, '--short') == compact_cpp.read_text()
    names = sample('mix.cpp','τυπ::έξ_κ τυπική_βιβλιοθήκη::έξ_κ τυπ::ροή_εξόδου έξ_κ τυπ::cout\n')
    assert translate(names).endswith(('std::cout '*5).strip()+'\n')
    assert 'std::unknown' in translate(sample('custom.cpp','std::unknown x;'))
    if cxx and shutil.which(cxx):
        assert execute(compact_cpp) == execute(expanded_cpp) == '1 2 3 4\n'
        assert len({execute(f) for f in outputs}) == 1
        print('PASS  C++ round trips, namespace variants and raw strings')
    elif '--optional' in sys.argv:
        print('SKIP  C++ execution (no C++ compiler found)')
    else:
        sys.exit('Set CXX to an installed C++ compiler')
