#!/usr/bin/env python3
"""Gives the flags of an allocation their names, at every place that passes them.

    python3 name_memflags.py <tree> [--check]

Can be run again on any tree: what is named already stays as it is. --check changes nothing and lists the places left.
The names are defined in include/realmemlib.h (the library's, moved there from memclass.h) and include/realmem.h (the game's).
"""
import os
import re
import sys

BITS = [(0x40000000, 'MEMF_POOL'), (0x80000000, 'MEMF_ZERO'), (0x20000000, 'MEMF_MAYFAIL'), (0x10000000, '0x10000000'),
        (0x10, 'MEMF_FROMTOP'), (0x40, 'MEMF_CLASSALIGN')]
# Function or constructor: the place of the flags among its arguments (from 0), and how many arguments it has.
CALLS = {
    'FILE_loadpack': (1, 2), 'FILE_loadpackz': (1, 2), 'FILE_loadz': (1, 2), 'FILE_loadsizez': (2, 3), 'FILE_loadsize': (2, 3),
    'FILE_loadbigheader': (1, 2), 'REAL__loadfileadr_': (1, 2), 'ASYNCFILE_load': (1, 2), 'gFileAlloc': (2, 3),
    'FILESYS_addbig': (1, 4), 'FILESYS_addbigsync': (1, 4), 'REAL__MEM_alloc': (2, 3), '_MEM_allocz': (2, 3),
    '_MEM_allocalign': (4, 5), 'MemPool_Alloc': (2, 6), 'CreateGridMesh': (2, 3), 'createLensFX': (1, 2),
    'InitTextures': (0, 1), 'beginLoad': (0, 1), 'loadFont': (1, 2), 'Font0': (0, 1), 'Font1': (0, 1), 'cFont': (0, 1),
    'open': (1, 2), 'openAsync': (1, 2), 'getFile': (1, 2), 'takeFile': (1, 3), 'requestFile': (1, 4),
    'BANK_AsyncLoad': (2, 3), 'BANK_AllocMem': (3, 4), 'STREAM_Create': (2, 4), 'STREAM_CreateInstance': (1, 3),
    'ASYNCSYS_Init': (1, 2), 'ASYNCSYS_QueueLoad': (3, 4), 'operator new': (2, 3), 'operator new[]': (2, 3), 'new': (1, 2),
}
CALL = re.compile(r'(?<![\w])(operator new(?:\[\])?|FileParser \w+|new|' +
                  '|'.join(re.escape(n) for n in CALLS if ' ' not in n and n != 'new') + r')( ?)\(')
NUMBER = re.compile(r'(?<![\w.])(0[xX][0-9A-Fa-f]+|\d+)(?![\w.])')
# Headers whose functions take the flags.
HEADERS = ['include/filesys.h', 'include/filesys_internal.h', 'include/asyncfile.h', 'include/memvars.h', 'src/bx/asyncbigfile.h',
           'src/ai/asyncbigfile.h', 'src/sound/fileparser.h', 'src/sound/bankmanager.h', 'src/sound/streamsys.h',
           'src/render/font.h', 'src/render/graphicsman.h']
WIDTH = 120


def named(text):
    """The names of a number, or None if it is 0 or has a bit without one."""
    value = int(text, 0)
    if not value:
        return None
    names = []
    for bit, name in BITS:
        if value & bit:
            names.append(name)
            value &= ~bit
    if value or names == ['0x10000000']:
        return None
    return ' | '.join(names)


def arguments(text, start):
    """The spans of the arguments after the bracket at start, and the end; None if it doesn't close."""
    depth, spans, begin, i = 0, [], start + 1, start
    while i < len(text):
        c = text[i]
        if c in '"\'':
            i += 1
            while text[i] != c:
                i += 2 if text[i] == '\\' else 1
        elif c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
            if not depth:
                spans.append((begin, i))
                return spans, i
        elif c == ',' and depth == 1:
            spans.append((begin, i))
            begin = i + 1
        i += 1
    return None


def rewrite(text, notes, path):
    edits = []
    for m in CALL.finditer(text):
        line = text[text.rfind('\n', 0, m.start()) + 1:m.start()]
        if '//' in line or line.startswith('INCLUDE_') or line.startswith('#'):
            continue
        name = 'FileParser' if m[1].startswith('FileParser') else m[1]
        place, count = CALLS.get(name, (1, 2))
        found = arguments(text, m.end() - 1)
        if not found or len(found[0]) != count:
            continue
        a, b = found[0][place]
        arg = text[a:b].strip()
        # The flags themselves, a choice (x ? 0 : 0x10), or a change (flags ^ 0x10).
        if not re.fullmatch(r'(\w+ \? \w+ : |\w+ \^ )?\w+', arg):
            continue
        for n in NUMBER.finditer(text, a, b):
            new = named(n[0])
            if new:
                edits.append((n.start(), n.end(), new))
            elif int(n[0], 0):
                notes.append('%s: %s in %s' % (path, n[0], arg))
    for m in re.finditer(r'\bmb_default = (0x10);', text):
        edits.append((m.start(1), m.end(1), named(m[1])))
    lines = set()
    for a, b, new in sorted(set(edits), reverse=True):
        text = text[:a] + new + text[b:]
        lines.add(a)
    if edits:
        text = wrap(text)
    return text, len(set(edits))


def wrap(text):
    """A line that the names made too long goes on after `new (...)`, or after the =."""
    out = []
    for line in text.split('\n'):
        if len(line) > WIDTH and 'MEMF_' in line and '//' not in line and not line.startswith('#'):
            pad = ' ' * (len(line) - len(line.lstrip()) + 4)
            m = re.search(r'(new \("[^"]*", [^()]*\)) (?=\w)', line)
            if not m:
                m = re.search(r'( =) (?=\S)', line)
            if m:
                out.append(line[:m.end(1)])
                line = pad + line[m.end():]
            elif line.lstrip().startswith(': ') and line.endswith(','):
                cut = line.rindex(', ', 0, WIDTH)
                out.append(line[:cut + 1])
                line = pad[2:] + line[cut + 2:]
        out.append(line)
    return '\n'.join(out)


LIB_NAMES = re.compile(r'^#define MEMF_\w+ .*\n', re.M)
LIB_COMMENT = '''// The flags of an allocation, in the low 16 bits: the class id, how to look for a free block, and what follows the data. A
// block keeps them in MEMBLOCK::type, and MEMCLASS::flags has the ones that all blocks of a class get. Descriptive names.
'''
GAME_NAMES = '''// The flags that operator new adds to the library's (MEMF_... in realmemlib.h). Descriptive names. 0x10000000 is also
// passed once (MeshAnimFrames), but nothing reads it.
#define MEMF_LIBRARY 0x3FFFFFF  // the bits that REAL__MEM_alloc gets
#define MEMF_MAYFAIL 0x20000000 // the caller goes on without the block; read by CreateGridMesh only
#define MEMF_POOL 0x40000000    // from the game's pool, not from the library
#define MEMF_ZERO 0x80000000    // filled with zeros, not with 0xDEADC0DE

'''


def headers(root, write):
    lib, cls, game = (os.path.join(root, 'include', n) for n in ('realmemlib.h', 'memclass.h', 'realmem.h'))
    texts = {p: open(p).read() for p in (lib, cls, game)}
    old = dict(texts)
    defines = ''.join(LIB_NAMES.findall(texts[cls]))
    if defines:
        texts[cls] = LIB_NAMES.sub('', texts[cls])
        texts[cls] = re.sub(r'// The low 16 bits of the flags of an allocation:.*?Descriptive names\.\n',
                            '// The bits of MEMBLOCK::type beside the flags of the allocation (MEMF_... in realmemlib.h). '
                            'Descriptive names.\n', texts[cls], flags=re.S)
        texts[lib] = texts[lib].replace('// Memory functions of EA', LIB_COMMENT + defines + '\n// Memory functions of EA', 1)
    if 'MEMF_POOL' not in texts[game]:
        t = texts[game].replace('// Both forms allocate from', GAME_NAMES + '// Both forms allocate from', 1)
        t = t.replace('(bit 0x40000000 of flags) or from REAL (the low 26 bits are its flags), and fill\n'
                      '// the block: with zeros if the sign bit of flags is set, otherwise',
                      '(MEMF_POOL) or from REAL, and fill the block:\n// with zeros (MEMF_ZERO), otherwise')
        t = t.replace('flags & 0x40000000', 'flags & MEMF_POOL').replace('flags & 0x3FFFFFF', 'flags & MEMF_LIBRARY')
        texts[game] = t.replace('flags & 0x80000000', 'flags & MEMF_ZERO')
    grid = os.path.join(root, 'src/render/ps2graphicsman.cpp')
    texts[grid] = old[grid] = open(grid).read()
    texts[grid] = texts[grid].replace('    if (flags & 0x20000000) {', '    if (flags & MEMF_MAYFAIL) {')
    texts[grid] = texts[grid].replace('// With flag 0x20000000 a mesh', '// With MEMF_MAYFAIL a mesh')
    for name in HEADERS:
        path = os.path.join(root, name)
        t = texts[path] = old[path] = open(path).read()
        if 'realmem' not in t:
            at = re.search(r'^#include ', t, re.M) or re.search(r'(?<=\n)\n', t[t.index('#define '):])
            if at.re.pattern.startswith('^#include'):
                t = t[:at.start()] + '#include "realmemlib.h"\n' + t[at.start():]
            else:
                pos = t.index('#define ') + at.start() + 1
                t = t[:pos] + '#include "realmemlib.h"\n\n' + t[pos:]
            texts[path] = t
    changed = [p for p in texts if texts[p] != old[p]]
    if write:
        for p in changed:
            open(p, 'w').write(texts[p])
    return changed


def main():
    root, check = sys.argv[1], '--check' in sys.argv
    changed = headers(root, not check)
    total, notes = 0, []
    for folder in ('src', 'include'):
        for d, _, files in os.walk(os.path.join(root, folder)):
            for f in sorted(files):
                if not f.endswith(('.cpp', '.c', '.h')):
                    continue
                path = os.path.join(d, f)
                text = open(path, encoding='utf-8', newline='').read()
                new, count = rewrite(text, notes, os.path.relpath(path, root))
                total += count
                if count:
                    print('%4d %s' % (count, os.path.relpath(path, root)))
                    if not check:
                        open(path, 'w', encoding='utf-8', newline='').write(new)
    for n in notes:
        print('not named:', n)
    print('%d places%s; other edits in %s' % (total, ' to name' if check else ' named',
                                              ' '.join(os.path.relpath(p, root) for p in changed) or 'no file'))


main()
