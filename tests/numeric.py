"""Run both exported numeric examples and check the C translation and decimal scale."""
from html import unescape
import json
from pathlib import Path
import re
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
binary = Path(sys.argv[1]).resolve()


def run(*cmd, status=0, stdin=None):
    r = subprocess.run(cmd, input=stdin, cwd=work, text=True, encoding='utf-8',
                       capture_output=True, timeout=60)
    if r.returncode != status:
        raise AssertionError((cmd, r.returncode, r.stdout[-400:], r.stderr[-1400:]))
    return r.stdout


def supports(std, source):
    return not subprocess.run(['gcc', '-std='+std, '-x', 'c', '-fsyntax-only', '-'],
                              cwd=work, input=source, text=True, capture_output=True).returncode


def page_examples(lang):
    page = (work/'docs'/lang/'numbers.html').read_text(encoding='utf-8')
    part = page.split('<section id="example">',1)[1].split('</section>',1)[0]
    code = [unescape(re.sub('<[^>]*>', '', v))
            for v in re.findall('<pre class="code"><code>(.*?)</code></pre>', part, re.S)]
    assert len(code)==2 and '<pre class="output">2739 42 42\n</pre>' in part
    return code


with tempfile.TemporaryDirectory() as tmp:
    work = Path(tmp)
    run(binary,'headers','include')
    run(binary,'docs','docs')
    std = 'c23' if supports('c23','int x;') else 'c2x'
    data = json.loads((root/'docs/catalog.json').read_text(encoding='utf-8'))
    assert len(run(binary,'σταθερές').splitlines())==len(data['literals'])==6
    for e in data['literals']:
        literal = e.get('prefix','') + e['example'] + e.get('suffix','')
        for term in (e['greek'],e['short'],e.get('prefix') or e['suffix']):
            assert '-> '+literal in run(binary,'literals',term)
        for cmd in ('show','search'):
            assert '-> '+literal in run(binary,cmd,e['short'])
    g,c = page_examples('en')
    assert [g,c]==page_examples('el')
    assert g==(root/'examples/numbers.c').read_text(encoding='utf-8')
    for src in (g,c):
        (work/'example.c').write_text(src, encoding='utf-8')
        run('gcc','-std='+std,'-Wall','-Werror','-Iinclude','example.c','-o','program')
        assert run(work/'program')=='2739 42 42\n'
    (work/'bases.c').write_text(g, encoding='utf-8')
    report = json.loads(run(binary,'portability','bases.c','--std','c17','--json',status=1))
    assert any(i['code']=='ELP001' and i['symbol']=='δυαδικό' for i in report['issues'])
    assert '0b101010' in run(binary,'explain','bases.c')
    source = r'''#include <ellinika-c/ellinika_language.h>
#define FACE 1
#if β16(FACE) != 0xFACE || β8(52) != 42 || β2(101010) != 42
#error literal changed
#endif
_Static_assert(δεκαεξαδικό(0ab3) == 2739, "hex");
_Static_assert(β16(FE)+1 == 255, "token boundary");
_Static_assert(οκταδικό(10) == 8, "octal");
_Static_assert(δυαδικό(00101010) == 42, "binary");
_Static_assert(_Generic(β16(ffU), unsigned int:1, default:0), "unsigned");
/* β16(00) δ64(1.0) */
const char *marker = "β8(77) δ64(1.00)";
ακ κύρια(κενό) { ακ β16_τιμή = 1'000; επέστρεψε β16_τιμή - 1000; }
'''
    (work/'tokens.c').write_text(source, encoding='utf-8')
    translated = run(binary,'translate','tokens.c')
    assert '0xFACE' in translated and '0xFE +1' in translated
    assert '/* β16(00) δ64(1.0) */' in translated and '"β8(77) δ64(1.00)"' in translated
    assert "β16_τιμή = 1'000; return" in translated
    (work/'plain.c').write_text(translated, encoding='utf-8')
    for file in ('tokens.c','plain.c'):
        run('gcc','-std='+std,'-Iinclude','-Werror',file,'-o','program')
        run(work/'program')
    early = '#include <ellinika-c/ellinika_language.h>\nακ κύρια(κενό){επέστρεψε β16(2a) - β8(52);}\n'
    (work/'early.c').write_text(early, encoding='utf-8')
    for standard in ('c90','c17'):
        run(binary,'compile','early.c','--std',standard,'-o','early','--','-pedantic-errors')
        run(work/'early')
    invalid = '#include <ellinika-c/ellinika_literals.h>\nint x = '
    for bad in ['β8(8)','δυαδικό(12)','β16(xy)','δ64(1)']:
        run('gcc','-std='+std,'-Iinclude','-x','c','-fsyntax-only','-',status=1,stdin=invalid+bad+';\n')
    lab = root/'docs/learning-labs/ref-quantum-el.c'
    translated = run(binary,'translate',lab)
    for check in ('quantum(1.0DD) != 0.1DD','quantum(1.00DD) != 0.01DD'):
        assert check in translated
    if supports(std,'_Decimal64 x=1.00DD; _Decimal32 y=0.1DF; _Decimal128 z=1.2DL;'):
        decimal = '''#include <ellinika-c/ellinika_language.h>
_Static_assert(_Generic(δ32(1.0), _Decimal32:1, default:0), "DF");
_Static_assert(_Generic(δ64(1.0), _Decimal64:1, default:0), "DD");
_Static_assert(_Generic(δ128(1.0), _Decimal128:1, default:0), "DL");
ακ κύρια(κενό){
    δεκ64 x = δεκαδική_σταθερά64(1.00);
    επέστρεψε x != δ64(1.0) || δ64(1e-2) != δ64(0.01)
        || δεκαδική_σταθερά32(0.1) != 0.1DF || δεκαδική_σταθερά128(0.1) != 0.1DL;
}
'''
        (work/'decimal.c').write_text(decimal, encoding='utf-8')
        run('gcc','-std='+std,'-Iinclude','decimal.c','-o','decimal')
        run(work/'decimal')
        expanded = run('gcc','-std='+std,'-Iinclude','-E','-P','decimal.c')
        assert '1.00DD' in expanded and '1.0DD' in expanded and '1e-2DD' in expanded
        print('PASS  native decimal constants, all widths, trailing zeros and exponent')
    else:
        print('SKIP  host lacks decimal floating constants')
    print('PASS  numeric guide, lookups, C90/C17/C23 bridge, invalid digits and quantum translation')
