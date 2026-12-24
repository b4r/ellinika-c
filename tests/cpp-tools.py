"""The C++ source tools run from the standalone executable without a compiler."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
binary = Path(sys.argv[1]).resolve()
env = dict(os.environ, CC='missing-cc', CXX='missing-cxx')


def run(*args, status=0):
    result = subprocess.run([binary, *args], cwd=work, env=env, encoding='utf-8',
                            capture_output=True, timeout=30)
    assert result.returncode == status, (args, result.stderr, result.stdout)
    return result.stdout if status == 0 or '--json' in args else result.stderr


with tempfile.TemporaryDirectory() as temp:
    work = Path(temp)
    schema = json.loads(run('portability', '--schema'))
    assert {'c2y', 'c++17', 'c++20', 'c++23'} <= set(schema['properties']['target_standard']['enum'])
    nested = work/'nested.cpp'
    nested.write_text('#include <ranges>\nauto a = std::views /* keep */ ::iota(1, 4);\n',encoding='utf-8')
    assert 'std::views::iota' in run('explain',nested)
    assert 'std::views::iota' in run('portability',nested,'--json',status=1)
    short = run('translate',nested,'--short')
    assert '/* keep */' in short and 'όψ_διαδ' in short
    assert 'std::filesystem::path' in run('cpp','τυπ::filesystem::path')
    assert 'reserved' in run('cpp','register')
    sample = r'''#include <span>
const char *s = u8R"tag(value " mιxed std::expected
    τυπ::όψη_περ)tag";
// std::expected \
    mιxed
std /* gap */ :: span<int> view;
τυπ::όψη_περ<ακ> second;
int vector = 1'000;
τυπική_βιβλιοθήκη::έξ_κ << β16(2a);
'''
    for suffix in ('.cc', '.cxx', '.C', '.cpp', '.hpp', '.hh', '.hxx', '.H'):
        source = work/('input'+suffix)
        source.write_bytes(sample.replace('\n','\r\n').encode())
        run('έλεγχος', source)
        report = run('εξήγησε', source)
        assert 'std::span  [C++20] <span>  line 6 / γραμμή 6  x2' in report
        assert 'std::cout' in report and 'β16' in report
        assert 'std::expected' not in report and 'std::vector' not in report
        audit = json.loads(run('portability', source, '--json', status=1))
        assert audit['target_standard'] == 'c++17' and not audit['host_probed']
        assert [(i['symbol'], i['line'], i['code']) for i in audit['issues']] == [('std::span', 6, 'ELP001')]
        assert not json.loads(run('φορητότητα', source, '--πρότυπο=c++20', '--json'))['issues']
    run('portability', source, '--std', 'c17', status=2)
    run('portability', source, '--std', 'c++26', status=2)
    run('explain', source, 'extra', status=2)
    source.write_text(sample+'int mιxed = 1;\n', encoding='utf-8')
    warning = run('lint', source, status=1)
    assert 'ELU003' in warning and ':10:5' in warning, warning
    run('lint', source, '--warnings-ok')
    source.write_text('auto raw = R"(abc\u202e)";', encoding='utf-8')
    run('lint', source, '--warnings-ok', status=1)
    source.write_bytes(b'int\x00 x;')
    for cmd in ('portability','explain'):
        run(cmd, source, status=2)
    source.write_text('δ64(1.0) β16(2a)\n', encoding='utf-8')
    assert run('translate', source, '--to', 'english') == 'δ64(1.0) 0x2a\n'
    source = work/'explicit.c'
    source.write_text('char8_t a;\nstd::expected<int,int> x;\n',encoding='utf-8')
    audit = json.loads(run('portability', source, '--std', 'c++20', '--json', status=1))
    assert [(i['symbol'], i['line']) for i in audit['issues']] == [('std::expected', 2)]
    run('portability', source, '--std', 'c++23')
    catalog = json.loads((root/'docs/catalog.json').read_text(encoding='utf-8'))
    # Method spellings are opt-in. The example's standard applies to that
    # program and cannot tell us the type of an arbitrary receiver.
    methods = catalog['cpp']['members']
    assert len(run('cpp','.').splitlines()) == len(methods)
    for m in methods:
        lookup = run('cpp','.'+m['c'])
        mode = catalog['cpp']['member_examples'][m['example_id']]['standard']
        assert m['summary_el'] in lookup and m['summary_en'] in lookup
        assert f"({mode}): cpp .{m['c']} --example" in lookup
    use = next(m for m in methods if m['c']=='get_stop_token')
    short, full = use['short'], use['greek']
    before = f'v.{short}();\n'
    nested.write_text(before,encoding='utf-8')
    assert ' -> .get_stop_token ' not in run('explain',nested)
    nested.write_text(before + '#include <ellinika-c/ellinika_members.hpp>\n'
                      f'v. /* gap */ {short}(); ptr->{full} ();\n'
                      f'v.{short}; v.get_stop_token(); {short}(); // v.{full}()\n'
                      f'auto text = R"(v.{short}())";\n',encoding='utf-8')
    report = run('explain',nested)
    assert ' -> .get_stop_token ' in report and 'line 3 / γραμμή 3  x2' in report
    assert use['summary_en'] in report and use['summary_el'] in report
    assert run('translate',nested,'--to','english').startswith(before)
    assert not json.loads(run('portability',nested,'--std=c++17','--json'))['issues']
    print('PASS  Bilingual method details and explicit member call analysis')
    # Header lookup and language profiles must also work without a compiler.
    inventories = {
        'atomic':96, 'chrono':87, 'ratio':33, 'filesystem':56, 'mutex':18,
        'shared_mutex':4, 'thread':7, 'future':13, 'execution':10,
        'condition_variable':4, 'stop_token':5, 'semaphore':2, 'latch':1, 'barrier':1,
        'algorithm':189, 'numeric':15, 'bit':14, 'numbers':26, 'cstdint':28, 'type_traits':231,
        'string':23, 'string_view':6, 'charconv':5, 'tuple':13, 'utility':30,
        'typeinfo':3, 'any':4, 'optional':5, 'expected':5, 'variant':12,
        'exception':13, 'stdexcept':9, 'system_error':13, 'concepts':31,
        'compare':22, 'functional':41, 'ios':31, 'iomanip':11, 'iostream':8,
        'istream':7, 'ostream':5, 'streambuf':3, 'sstream':12, 'fstream':12, 'spanstream':12,
        'cctype':14, 'cfenv':13, 'cinttypes':7, 'clocale':3, 'cmath':250,
        'csetjmp':2, 'csignal':3, 'cstdarg':1, 'cstddef':6, 'cstdio':48,
        'cstdlib':42, 'cstring':23, 'ctime':15, 'cuchar':8, 'cwchar':62, 'cwctype':21,
    }
    for mode, count in [('c++17',83), ('c++20',98), ('c++23',107)]:
        listing = run('cpp','--header','--std',mode)
        assert len(listing.splitlines()) == count
        assert listing == run('συνσυν','--κεφαλίδα','--πρότυπο='+mode)
        for h in inventories:
            if mode < catalog['cpp']['headers'][h]['standard'].lower():
                run('cpp','--header',h,'--std',mode,status=1)
                continue
            lines = run('cpp','--header',h,'--std',mode)
            assert lines == run('συνσυν','--κεφαλίδα='+h,'--πρότυπο',mode)
            expected = {e['c'] for e in catalog['cpp']['entries']
                        if h in (e.get('header'), e.get('also_in'), *e.get('additional_headers',[]))
                        and e.get('standard','C++17').lower()<=mode}
            actual = [line.split(' -> ')[1].split(' ')[0] for line in lines.splitlines()[:-1]]
            assert set(actual) == expected and len(actual) == len(expected)
            assert f'<{h}>  [{mode}]  {len(actual)} names' in listing
    assert '0 names' in run('cpp','--header','version')
    assert run('cpp','--header=algorithm') == run('cpp','--header','algorithm','--std=c++23')
    for args in [('--header=',),('--header','bit','--std'),('--header','bit','--std=c17'),
                 ('--header','bit','garbage'),('--header','numeric','--std=c++20','bad')]:
        run('cpp',*args,status=2)
    run('cpp','--header','missing',status=1)
    summary = run('coverage')
    for h, n in inventories.items():
        assert any(line.split()==[h,f'{n}/{n}'] for line in summary.splitlines())
    assert 'std::remove ' in run('cpp','--header','cstdio')
    assert 'std::remove ' in run('cpp','--header','algorithm')
    assert 'std::fopen ' in run('cpp','τυπ::β_άν_αρχ')
    assert run('cpp','τυπ::β_αποκ_ε','--example=en') == run('cpp','std::truncl','--example=en')
    assert 'std::truncl(-2.75L)' in run('cpp','std::truncl','--example=en')
    assert 'std::mbrtoc8 ' not in run('cpp','--header','cuchar','--std','c++17')
    assert 'std::mbrtoc8 ' in run('cpp','--header','cuchar','--std','c++20')
    nested.write_text('τυπ::πρ_γέμ_διαδ(a, 4);\n', encoding='utf-8')
    restored = run('translate',nested,'--to','english')
    assert '#include <algorithm>' in restored and '#include <numeric>' in restored
    assert 'std::ranges::iota(a, 4)' in restored
    for header in ('tuple','variant','array','utility'):
        assert 'std::get ' in run('cpp','--header',header)
        source = f'#include <{header}>\nauto value = std::get<0>(item);\n'
        nested.write_text(source, encoding='utf-8')
        greek = run('translate',nested,'--short')
        assert 'τυπ::στ_πλδ<0>' in greek
        nested.write_text(greek, encoding='utf-8')
        assert run('translate',nested,'--to','english') == source
    nested.write_text('τυπ::στ_πλδ<0>(item);\n', encoding='utf-8')
    assert '#include <tuple>' in run('translate',nested,'--to','english')
    for header, symbol, minimum in [('string','std::u8string','c++20'),
                                    ('functional','std::bind_back','c++23'),
                                    ('utility','std::forward_like','c++23')]:
        for mode in ('c++17','c++20','c++23'):
            assert (symbol+' ' in run('cpp','--header',header,'--std',mode)) == (mode>=minimum)
    # A nested namespace, a scoped enumerator, and a user-defined function
    # sharing a leaf name must survive both translation directions.
    fragment = ('#include <functional>\n#include <charconv>\n'
                'auto p = std::placeholders::_1;\n'
                'auto f = std::chars_format::fixed;\n'
                'auto n = app::stod("42");\n')
    for style in ('--short','--full'):
        nested.write_text(fragment,encoding='utf-8')
        generated = run('translate',nested,style)
        assert 'app::stod("42")' in generated and '::fixed' in generated
        assert 'std::placeholders::_1' not in generated and 'std::chars_format' not in generated
        nested.write_text(generated,encoding='utf-8')
        assert run('translate',nested,'--to','english') == fragment
    print('PASS  C++ header lookups, bilingual mode filters and name inventories')
    programs = sorted((root/'examples').glob('cpp-*.cpp'))
    for src in programs:
        meta = catalog['cpp']['examples'].get(src.stem.removeprefix('cpp-lib-'), {})
        if src.stem.startswith('cpp-method-'):
            meta = catalog['cpp']['member_examples'][src.stem.removeprefix('cpp-method-')]
        mode = meta.get('standard','C++17').lower()
        run('lint', src)
        assert ' -> main ' in run('explain', src)
        audit = json.loads(run('portability', src, '--std', mode, '--json'))
        assert audit['target_standard'] == mode and not audit['issues']
    print(f'PASS  C++ analysis without a compiler, raw strings, Unicode and {len(programs)} programs')
