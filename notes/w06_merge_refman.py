#!/usr/bin/env python3
"""cAIUnknownRefMan is cCourseResolve_Common: merges the two classes and renames every use.

Run in the root of a worktree whose src/, include/ and config/us/symbol_addrs.txt have no open changes. Safe to run
twice. On a branch that already has the merged class it only replaces the old name in the branch's own code."""
import re, subprocess, sys

OLD, NEW = 'cAIUnknownRefMan', 'cCourseResolve_Common'
PS2, REF, OBJ = 'src/main/courseresolve_ps2.h', 'src/ai/airefman.h', 'src/object/objunknown346488.h'
RES = 'src/util/courseresolve.cpp'
EVIDENCE = '''// The class that finds the course's records by index or hash and turns their offsets into pointers (RTTI name). That
// the lookups are its own functions and not those of a member is inferred: its type info is built by __rtti_user, so it
// has no base class; func_00185DD0 calls the lookups on a cCourseResolve*; all of them are in courseresolve_common, and
// the copies of the inline ones end right before this class's type info (0x255568).
'''

def rd(p): return open(p, encoding='utf-8', newline='').read()
def wr(p, s): open(p, 'w', encoding='utf-8', newline='').write(s)
def cls(s, name):
    m = re.search(r'(?:^//[^\n]*\n)*^class ' + name + r' \{\n.*?^\};\n', s, re.S | re.M)
    return m[0] if m else None

dirty = subprocess.run(['git', 'status', '--short', '--', 'src', 'include', 'config/us/symbol_addrs.txt'],
                       capture_output=True, text=True, check=True).stdout
if dirty and '--dirty-ok' not in sys.argv:
    sys.exit('commit these first (or pass --dirty-ok):\n' + dirty)

ref, ps2 = rd(REF), rd(PS2)
man, common = cls(ref, OLD), cls(ps2, NEW)
if man and common:
    member = re.search(r'    /\* 0x00 \*/ cAIUnknownRefMan RefMan;[^\n]*\n', common)
    if not member:
        sys.exit('the RefMan member of %s is not where it was: merge by hand' % NEW)
    body = man[man.index('public:\n') + 8:man.rindex('};')]
    merged = common.replace(member[0], body.rstrip('\n') + '\n')
    merged = EVIDENCE + merged[merged.index('class ' + NEW):]
    fwd = ''.join('struct %s;\n' % f for f in sorted(set(re.findall(r'\bt(?:PS2\w+|ResolveFile)\b', common))))
    wr(PS2, ps2.replace(common + '\n', '', 1))
    wr(REF, ref.replace(man, fwd + '\n' + merged, 1))
    s = rd(RES)
    s = s.replace('reinterpret_cast<cAIUnknownRefMan*>(&D_00346488)', '&D_00346488.Resolver')
    cast = '    cAIUnknownRefMan* man = reinterpret_cast<cAIUnknownRefMan*>(resolve);\n'
    if cast in s:
        s = s.replace(cast, '').replace('man->', 'resolve->')
    wr(RES, s)
    s = rd(OBJ)
    s = s.replace(OLD + ' Resolver;', 'cCourseResolve Resolver;')
    s = s.replace('#include "ai/airefman.h"', '#include "util/courseresolve.h"')
    s = re.sub(r'    /\* 0x10 \*/ char Unknown10\[4\];[^\n]*\n', '', s)
    wr(OBJ, s)
    print('merged the classes')
elif man:
    sys.exit('%s has %s, but %s has no %s: merge by hand' % (REF, OLD, PS2, NEW))
else:
    print('the classes are merged already')

files = subprocess.run(['git', 'ls-files', '-co', '--exclude-standard', '--', 'src', 'include',
                        'config/us/symbol_addrs.txt'], capture_output=True, text=True, check=True).stdout.split('\n')
changed = 0
for p in filter(None, files):
    try: s = rd(p)
    except (FileNotFoundError, UnicodeDecodeError): continue
    t = s.replace('16' + OLD, '21' + NEW).replace(OLD, NEW)
    t = re.sub(r'(\.|->)RefMan\.', r'\1', t)                       # x.RefMan.Header, x->RefMan.Header
    if re.search(r'\b' + NEW + r'\b|cCourseResolve_PS2', t):
        t = t.replace('(&RefMan)', '(this)')
        t = re.sub(r'(?<![\w.>])RefMan\.', '', t)                   # inside the class's own functions
    if t != s: wr(p, t); changed += 1
print(changed, 'files changed')
