#!/usr/bin/env python3
"""Check the rendered course, then compile lessons and reader exercises."""
from html import unescape
from pathlib import Path
from tempfile import TemporaryDirectory
import os
import re
import shutil
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root/'tools'))
from manual_lessons import guides_for


def examples(edition):
    cases = []
    list(guides_for(edition, lambda s:'', lambda *a:'', lambda *a:'', lambda *a:'',
                    lambda *a:cases.append(a)))
    page = (root/'docs/site'/edition/'learn.html').read_text(encoding='utf-8')
    sections = dict(re.findall(r'<section id="([^"]+)">(.*?)</section>', page, re.S))
    order = [case[0] for case in cases]
    assert list(sections)[:len(order)] == order
    assert order.index('updates') < order.index('remainder') < order.index('flow')
    assert order.index('by-value') < order.index('pointers') < order.index('functions')
    assert order.index('arrays') < order.index('array-parameters') < order.index('memory')
    for number, (name, c, el, expected) in enumerate(cases, 1):
        body = sections[name]
        assert body.startswith(f'<h2>{number}. '), name
        blocks = re.findall(r'<pre class="(?:code|output)">(.*?)</pre>', body, re.S)
        assert [unescape(re.sub('<[^>]*>', '', b)) for b in blocks] == [el, c, expected], name
    for name in ('updates','pointers','flow'):
        assert '<table class="trace">' in sections[name], name
    return cases


cases = examples('en')
assert cases == examples('el'), 'English/Greek tutorial example drift'
by_name = {name:(c,el) for name,c,el,_ in cases}
programs = [(name, c, el, out, 0) for name,c,el,out in cases]


def exercise(name, before, after, out, status=0):
    """Apply one of the proposed edits to each spelling of a lesson."""
    variants = []
    for src in by_name[name]:
        assert before in src, (name, before)
        variants.append(src.replace(before, after, 1))
    programs.append((name+'-exercise', *variants, out, status))


exercise('updates', 'x = i++', 'x = ++i', '5 5\n6 6\n6 5\n4 4\n')
exercise('remainder', '-7 % 2', '(-7 % 2 == 1)', '3 1\n4 0\n-3 0\n')
exercise('division', ')n / 2', ')(n / 2)', '3.0 3.5 3.0\n')
exercise('conditions', 'i = 3', 'i = 0', '')
exercise('flow', '== 0', '!= 0', '4\n')
exercise('flow', '++i', 'i++', '6\n')
exercise('pointers', 'p = &copy;', '', '42 41 42\n7 41 7\n')
exercise('functions', '++(*p)', '++*p', '42\n')
exercise('array-parameters', 'sum += p[i]', 'sum += *(p + i)', '12\n')
exercise('strings', '"abc";', r'''"abc"; s[1] = '\0';''', '1 4\n')
exercise('structures', 'q->y', '(*q).y', '3 5\n')
exercise('errors', '"42"', '"42x"', '', 1)
exercise('errors', '"42"', '"x42"', '', 1)
exercise('errors', '"42"', '"0"', '0\n')

count = 0
compilers = ['gcc'] + (['clang'] if os.getenv('ELLINIKA_TEST_CLANG') == '1' else [])
for compiler in compilers:
    if not shutil.which(compiler):
        print(f'SKIP {compiler}: not installed')
        continue
    with TemporaryDirectory() as td:
        work = Path(td)
        for name,c,el,expected,status in programs:
            for lang,src in [('c',c),('el',el)]:
                file = work/(name+'-'+lang+'.c')
                file.write_text(src, encoding='utf-8')
                exe = work/'program'
                subprocess.run([compiler,'-std=c17','-Wall','-Wextra','-Wpedantic','-Werror',
                                '-I'+str(root/'include'),str(file),'-o',str(exe)],
                               check=True,timeout=20)
                run = subprocess.run([exe], cwd=work, env=dict(os.environ,LC_ALL='C'),
                                     stdout=subprocess.PIPE,timeout=8)
                assert (run.returncode,run.stdout) == (status,expected.encode()), (
                    compiler,name,lang,run.returncode,run.stdout,status,expected)
                count += 1
assert count > 0
print(f'PASS: {len(cases)} paired lessons and {len(programs)-len(cases)} paired variations '
      f'({count} compilations, exact stdout and exit status checks)')
