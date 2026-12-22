"""Check the real host, then type-check both branches even without Annex K."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
tool = Path(sys.argv[1]).resolve()
catalog = json.loads((root/'docs/catalog.json').read_text(encoding='utf-8'))
rows = [e for e in catalog['entries'] if e['standard']=='C11 (Annex K)']
assert len(rows) == 11
cc = os.environ.get('CC') or 'gcc'
report = json.loads(subprocess.check_output([tool,'features','--std','c17','--json'],encoding='utf-8'))
check = '#define __STDC_WANT_LIB_EXT1__ 1\n#include <string.h>\n'
for e in rows:
    probe = check+'#ifndef __STDC_LIB_EXT1__\n#error Missing Annex K\n#endif\n'
    probe += 'int main(void){(void)&'+e['c']+';return 0;}\n'
    p = subprocess.run([cc,'-std=c17','-x','c','-fsyntax-only','-'],input=probe,capture_output=True,text=True)
    assert report['api_probes'][e['c']]['available'] == (p.returncode==0), e['c']

# Type-check the printed declarations against the printed examples. No
# implementations are supplied, linked, or counted as native execution.
declarations = ('#include <stddef.h>\n#ifndef __STDC_LIB_EXT1__\n'
                'typedef int errno_t;\ntypedef size_t rsize_t;\n'+
                '\n'.join(e['c_declaration'] for e in rows)+'\n#endif\n')
with tempfile.TemporaryDirectory() as temp:
    for row in rows:
        ex = row['examples'][0]
        for field in ('code','c_code'):
            code = ex[field].replace('#if defined(__STDC_LIB_EXT1__)', '#if 1')
            code = code.replace('#include <stdlib.h>\n','#include <stdlib.h>\n'+declarations)
            subprocess.run([cc,'-std=c17','-Wall','-Wextra','-Werror','-I'+str(root/'include'),
                            '-x','c','-fsyntax-only','-'],input=code,cwd=temp,encoding='utf-8',check=True)
print('PASS  Annex K host probes and 22 syntax-only checks of optional branches')
