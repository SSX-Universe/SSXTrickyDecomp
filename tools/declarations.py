#!/usr/bin/env python3
"""Find declarations that disagree with the definition of the same thing.

GCC links a function by its name and parameters, a variable by its name alone, and takes `struct X` for `class X`. So a
declaration in a .cpp, or in a header that isn't the owner's, can have another return type, type or class key and still
link. Other compilers put these into the name, and the reader is told something wrong. Reported, over src/ and include/:

    return    a free function declared with another return type than its definition
    type      a variable declared with another type than its definition
    linkage   a function defined with C linkage and declared without it, or the other way round. A definition in a .cpp has C
              linkage where the file includes a header that declares the function so
    key       a class named with `struct`, or a struct with `class`
    twice     a variable with two definitions in one .cpp, or in two files. GCC 2.95 takes `int x;` before `int x = 0;`, standard C++
              doesn't. In a .c that is legal, and a const variable of a .cpp belongs to that file alone
    builds    a variable with one definition for each build: two in different branches of an #if. One definition that serves both, with
              an extern above it, is better
Something nobody defines in C++ (its code is still assembly, or the definition is in a library) is compared with its other
declarations; the one in a header counts as the right one.

    tools/declarations.py              all findings; exit status 1 if one isn't in the list of known ones
    tools/declarations.py --repeated   lists what a .cpp declares although another file defines it: right, but it belongs
                                       in the owner's header. No error, exit status 0
    tools/declarations.py --selftest   plants wrong declarations in a small tree and checks that each is found
Known findings, each with its reason: doc/evidence/declarations_known.tsv (kind, name, file, reason). A row that doesn't occur
any more fails too. Not looked at: class members (the compiler checks them), static functions, local declarations in a body.
"""
import re
import sys
import tempfile
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
KNOWN = "doc/evidence/declarations_known.tsv"
KINDS = ("return", "type", "linkage", "key", "twice", "builds")

NOISE = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"', re.M)
DIRECTIVE = re.compile(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", re.M)
IF0 = re.compile(r"^[ \t]*#[ \t]*if[ \t]+0\b.*?^[ \t]*#[ \t]*(?:endif|else)\b[^\n]*", re.S | re.M)
CONDITION = re.compile(r"[ \t]*#[ \t]*(ifdef|ifndef|if|elif|else|endif)\b(.*)")
TOKEN = re.compile(r"[A-Za-z_]\w*|\d[\w.]*|::|\.\.\.|\[\]|\S")
WORD = re.compile(r"[A-Za-z_]\w*\Z")
ATTRIBUTE = re.compile(r"\b(?:__attribute__|__asm__|asm)\s*\(")
CLASS_KEY = re.compile(r"\b(class|struct|union)\s+([A-Za-z_]\w*)\s*([:{;]?)(?!:)")
STORAGE = {"extern", "static", "inline", "__inline", "__inline__", "virtual", "register", "typedef", "friend", "explicit"}
BASE = {"unsigned", "signed", "int", "char", "short", "long", "float", "double", "void", "bool", "wchar_t"}
KEYS = {"class", "struct", "union", "enum"}
CV = {"const", "volatile"}
NOT_NAMES = BASE | KEYS | CV | STORAGE | {"return", "operator", "if", "while", "for", "switch", "sizeof", "using", "namespace",
                                         "template", "public", "private", "protected", "else", "do", "delete", "new"}


def blank(match):
    """The matched text replaced by something neutral with the same number of lines."""
    text = match.group()
    return ('""' if text[0] == '"' else "0" if text[0] == "'" else " ") + "\n" * text.count("\n")


def clean(text):
    text = IF0.sub(lambda m: "\n" * m.group().count("\n"), text)
    # extern "C" is the one string that matters.
    text = re.sub(r'extern\s+"C"', "extern __C__", text)
    text = NOISE.sub(blank, text)
    return DIRECTIVE.sub(lambda m: "\n" * m.group().count("\n"), text)


def conditions(text):
    """For each line, the names of the #if's around it, each with whether it must be defined."""
    text = NOISE.sub(blank, text)
    out, stack = [], []
    for row in text.split("\n"):
        m = CONDITION.match(row)
        if m:
            word, rest = m.group(1), m.group(2).strip()
            if word in ("ifdef", "ifndef", "if"):
                n = re.fullmatch(r"(!?)\s*defined\s*\(?\s*(\w+)\s*\)?", rest)
                name = rest if word != "if" else n.group(2) if n else rest
                stack.append((name, word == "ifdef" or word == "if" and not (n and n.group(1))))
            elif stack and word in ("else", "elif"):
                stack.append((stack[-1][0], not stack.pop()[1]))
            elif stack and word == "endif":
                stack.pop()
        out.append(dict(stack))
    return out


def together(a, b):
    """Whether two places can be compiled in one build."""
    return all(b.get(name, wanted) == wanted for name, wanted in a.items())


def closing(text, at, pair="{}"):
    """The place behind the bracket that closes the one at `at`."""
    depth = 0
    for m in re.compile("[%s]" % re.escape(pair)).finditer(text, at):
        depth += 1 if m.group() == pair[0] else -1
        if depth == 0:
            return m.end()
    return len(text)


def statements(text, start=0, end=None, c=False):
    """(offset, head, has a body, C linkage) of everything at namespace scope."""
    end = len(text) if end is None else end
    at = start
    stop = re.compile(r"[;{(}]")
    while at < end:
        i = at
        while True:
            m = stop.search(text, i, end)
            if not m:
                return
            if m.group() == "(":
                i = closing(text, m.start(), "()")
                continue
            break
        head = text[at:m.start()]
        words = head.split()
        if m.group() == "}":
            at = m.end()
        elif m.group() == ";":
            yield at, head, False, c
            at = m.end()
        else:
            close = closing(text, m.start())
            if words == ["extern", "__C__"]:
                yield from statements(text, m.end(), close - 1, True)
                at = close
            elif words[:1] == ["namespace"]:
                at = close  # its members have other names; nothing in them is declared twice
            elif "=" in head and not re.search(r"\boperator\b", head) or (words and any(w in KEYS for w in words) and "(" not in head):
                # An initialiser, or a class with perhaps a variable behind it.
                semi = text.find(";", close, end)
                semi = end if semi < 0 else semi
                yield at, head + (" __BODY__ " + text[close:semi] if "=" not in head else ""), "=" in head, c
                at = semi + 1
            else:
                yield at, head, True, c
                at = close


def strip_attributes(head):
    while True:
        m = ATTRIBUTE.search(head)
        if not m:
            return head
        head = head[:m.start()] + " " + head[closing(head, m.end() - 1, "()"):]


def split_top(tokens, separator=","):
    out, depth = [[]], 0
    for t in tokens:
        depth += t in "([{<" if len(t) == 1 else 0
        depth -= t in ")]}>" if len(t) == 1 else 0
        if t == separator and depth == 0:
            out.append([])
        else:
            out[-1].append(t)
    return out


class Types:
    """Types in one spelling: typedefs resolved, class keys and the order of the words left out."""

    def __init__(self):
        self.typedefs = {}

    def spell(self, tokens, depth=0):
        out, base = [], []
        const = set()

        def flush():
            if base:
                b = [w for w in base if w not in ("signed",) or "char" in base]
                if "int" in b and len(b) > 1:
                    b.remove("int")
                out.extend(sorted(b) or ["int"])
                base.clear()
            out.extend(sorted(const))
            const.clear()
        for t in tokens:
            if t in KEYS or t in STORAGE or t == "__C__":
                continue
            if t in CV:
                const.add(t)
            elif t in BASE:
                base.append(t)
            elif t in self.typedefs and depth < 8:
                inner = self.spell(self.typedefs[t], depth + 1).split()
                if len(inner) == 1 or all(i in BASE for i in inner):
                    base.extend(inner) if all(i in BASE for i in inner) else base.append(inner[0])
                else:
                    flush()
                    out.extend(inner)
            elif WORD.match(t):
                base.append(t)
            else:
                flush()
                out.append(t)
        flush()
        return " ".join(out)

    def parameter(self, tokens):
        tokens = split_top(tokens, "=")[0]
        if "(" in tokens:  # a pointer to a function: the name stands behind the first star
            i = tokens.index("(")
            if i + 2 < len(tokens) and tokens[i + 1] in "*&" and WORD.match(tokens[i + 2]):
                del tokens[i + 2]
            # The names of its own parameters don't count either.
            j = max(k for k, t in enumerate(tokens) if t == "(")
            inner = [self.parameter(p) for p in split_top(tokens[j + 1:-1])]
            return self.spell(tokens[:j]) + " ( " + ", ".join(p for p in inner if p != "void") + " )"
        array = "[" in tokens or "[]" in tokens
        if array:
            tokens = tokens[:min(i for i, t in enumerate(tokens) if t in ("[", "[]"))]
        named = [t for t in tokens if t not in CV and t not in KEYS]
        if len(named) > 1 and WORD.match(tokens[-1]) and tokens[-1] not in BASE | CV:
            tokens = tokens[:-1]
        if not array and tokens and tokens[-1] in CV:  # const of the parameter itself
            if "*" in tokens[:-1]:
                tokens = tokens[:-1]
        spelled = self.spell(tokens)
        if array:
            spelled += " *"
        if "*" not in spelled and "&" not in spelled:
            spelled = " ".join(w for w in spelled.split() if w not in CV)
        return spelled


class Entry:
    def __init__(self, name, file, line, defined, spelled, c, shown):
        self.name, self.file, self.line, self.defined = name, file, line, defined
        self.type, self.c, self.shown = spelled, c, shown
        self.when, self.external = {}, True

    def place(self):
        return "%s:%d" % (self.file, self.line)


def declarator(head):
    """(tokens before the name, name, tokens of the parameters or None, tokens behind) or None."""
    tokens = TOKEN.findall(head)
    if "operator" in tokens:
        i = tokens.index("operator")
        j = i + 1
        while j < len(tokens) and (tokens[j] != "(" or j == i + 1 and tokens[j + 1:j + 2] == [")"]):
            j += 2 if tokens[j] == "(" else 1
        if i and tokens[i - 1] == "::":
            return None
        name, start = "operator" + "".join(tokens[i + 1:j]), j
    else:
        start = tokens.index("(") if "(" in tokens else None
        if start is None or start == 0 or not WORD.match(tokens[start - 1]) or tokens[start - 1] in NOT_NAMES:
            return None
        i, name = start - 1, tokens[start - 1]
        if i and tokens[i - 1] in ("::", "~"):
            return None
    if start >= len(tokens) or tokens[start] != "(":
        return None
    depth, end = 0, start
    for end in range(start, len(tokens)):
        depth += tokens[end] == "("
        depth -= tokens[end] == ")"
        if depth == 0:
            break
    return tokens[:i], name, tokens[start + 1:end], tokens[end + 1:]


def scan(root):
    """All free functions, variables and class keys of a tree."""
    types, texts, includes, when = Types(), {}, {}, {}
    for top in ("include", "src"):
        for path in sorted((root / top).rglob("*")):
            if path.suffix in (".h", ".c", ".cpp", ".inc"):
                name = path.relative_to(root).as_posix()
                raw = path.read_text(encoding="utf-8", errors="replace")
                texts[name] = clean(raw)
                when[name] = conditions(raw)
                includes[name] = [(m.group(1), path.parent.relative_to(root).as_posix()) for m in INCLUDE.finditer(raw)]
    found = {}
    for name, text in texts.items():
        found[name] = list(statements(text, c=name.endswith(".c")))
        for _, head, _, _ in found[name]:
            tokens = TOKEN.findall(head)
            if tokens[:1] == ["typedef"] and "(" not in tokens and "[" not in tokens and "__BODY__" not in tokens:
                if len(tokens) > 2 and not (len(tokens) == 4 and tokens[1] in KEYS and tokens[2] == tokens[3]):
                    types.typedefs[tokens[-1]] = tokens[1:-1]
    functions, variables, keys, uses = defaultdict(list), defaultdict(list), {}, defaultdict(list)
    for name, text in texts.items():
        line_starts = [m.end() for m in re.finditer("\n", text)]

        def line(offset):
            import bisect
            return bisect.bisect(line_starts, offset) + 1
        for offset, head, body, c in found[name]:
            offset += len(head) - len(head.lstrip())
            words = head.split()
            if not words or words[0] in ("typedef", "using", "template", "friend"):
                continue
            head = strip_attributes(head)
            if "__BODY__" in head:
                m = re.search(r"\b(class|struct|union)\s+([A-Za-z_]\w*)", head)
                if m:
                    keys.setdefault(m.group(2), set()).add(m.group(1))
                before, _, behind = head.partition("__BODY__")
                if not behind.strip() or not m:
                    continue
                head = before[:m.end()] + " " + behind
                words = head.split()
            c_linkage = c or "__C__" in head
            if "static" in words:
                continue
            initial = head.split("=")[0] if "operator" not in head else head
            d = declarator(initial)
            tokens = TOKEN.findall(initial)
            if d and not (body and "=" in head and "operator" not in head):
                before, title, parameters, _ = d
                if not [t for t in before if t not in STORAGE and t != "__C__"] or "::" in before:
                    continue
                spelled = [types.parameter(p) for p in split_top(parameters)]
                signature = ", ".join("" if p == "void" else p for p in spelled)
                result = types.spell(before)
                entry = Entry(title, name, line(offset), body, result, c_linkage, " ".join(before))
                functions[title, signature].append(entry)
            elif "(" not in tokens and tokens and "::" not in tokens and len(tokens) > 1:
                defined = "extern" not in tokens or "=" in head
                parts = split_top(tokens)
                first = parts[0]
                cut = next((i for i, t in enumerate(first) if t in ("[", "[]")), len(first))
                lead = first[:cut - 1]
                while lead and lead[-1] in "*&":
                    lead = lead[:-1]
                if not [t for t in lead if t not in STORAGE and t != "__C__" and t not in KEYS]:
                    continue
                for part in [first[len(lead):]] + parts[1:]:
                    cut = next((i for i, t in enumerate(part) if t in ("[", "[]")), len(part))
                    if not cut or not WORD.match(part[cut - 1]) or part[cut - 1] in NOT_NAMES:
                        continue
                    dims = "".join(part[cut:]).replace("[]", "[?]")
                    dims = re.sub(r"\[[^\]]*[A-Za-z_][^\]]*\]", "[?]", dims)
                    spelled = types.spell(lead + part[:cut - 1])
                    entry = Entry(part[cut - 1], name, line(offset), defined, (spelled, dims), c_linkage,
                                  " ".join(t for t in lead + part[:cut - 1] if t not in STORAGE) + dims)
                    entry.when = when[name][entry.line - 1]
                    # In C++ a const variable without extern belongs to its file alone.
                    whole = lead + part[:cut - 1]
                    stars = [i for i, t in enumerate(whole) if t in "*&"]
                    entry.external = "extern" in tokens or name.endswith(".c") or "const" not in whole[stars[-1] if stars else 0:]
                    variables[entry.name].append(entry)
        if not name.endswith(".c"):
            for m in CLASS_KEY.finditer(text):
                uses[m.group(2)].append((m.group(1), name, line(m.start())))
    seen = {}

    def sees(name):
        """The files a file includes, with those they include."""
        if name not in seen:
            seen[name] = {name}
            todo = [name]
            while todo:
                for file, folder in includes[todo.pop()]:
                    file = next((f for f in ("%s/%s" % (d, file) for d in (folder, "include", "src")) if f in texts), None)
                    if file and file not in seen[name]:
                        seen[name].add(file)
                        todo.append(file)
        return seen[name]
    # A function takes C linkage from a declaration it follows.
    for entries in functions.values():
        c_files = {e.file for e in entries if e.c}
        if c_files:
            for e in entries:
                e.c = e.c or bool(c_files & sees(e.file))
    return functions, variables, keys, uses


def same_type(a, b):
    if a[0] != b[0]:
        return False
    x, y = re.findall(r"\[(.*?)\]", a[1]), re.findall(r"\[(.*?)\]", b[1])
    return len(x) == len(y) and all(p == q or "?" in (p, q) or number(p) == number(q) for p, q in zip(x, y))


def number(text):
    try:
        return int(text.rstrip("uUlL"), 0)
    except ValueError:
        return text


def right_one(entries):
    """The definition, or with none the declaration to go by: the first in a header."""
    return next((e for e in entries if e.defined), None) or next((e for e in entries if e.file.endswith(".h")), entries[0])


def home(entries, right):
    """Where the one declaration belongs: the header that has it already, or the one of the file with the definition."""
    good = [e.file for e in entries if e.file.endswith(".h") and e.type == right.type and e.c == right.c]
    own = re.sub(r"(_data)?\.\w+$", ".h", right.file)
    header = own if own in good or not good else good[0]
    return "; include %s instead" % header if header in good else "; it belongs in %s" % header


def findings(root):
    functions, variables, keys, uses = scan(root)
    out = []
    for (name, _), entries in sorted(functions.items()):
        right = right_one(entries)
        for e in entries:
            what = "defined" if right.defined else "declared"
            if e.type != right.type:
                out.append(("return", name, e.file, e.line, "`%s`, %s `%s` in %s" % (e.shown, what, right.shown, right.place()) + home(entries, right)))
            if e.c != right.c and not right.file.endswith(".h"):
                out.append(("linkage", name, e.file, e.line, "%s linkage, %s with %s linkage in %s" %
                            ("C" if e.c else "C++", what, "C" if right.c else "C++", right.place()) + home(entries, right)))
    for name, entries in sorted(variables.items()):
        right = right_one(entries)
        for e in entries:
            if not same_type(e.type, right.type):
                out.append(("type", name, e.file, e.line, "`%s`, %s `%s` in %s" %
                            (e.shown, "defined" if right.defined else "declared", right.shown, right.place()) + home(entries, right)))
        real = [e for e in entries if e.defined and e.external]
        for i, e in enumerate(real):
            earlier = [o for o in real[:i] if o.file != e.file or not e.file.endswith(".c")]
            both = [o for o in earlier if together(e.when, o.when)]
            if both:
                out.append(("twice", name, e.file, e.line, "defined already in %s: keep one definition, with extern at the other" %
                            both[0].place()))
            elif earlier:
                out.append(("builds", name, e.file, e.line, "defined for the other build in %s: one definition can serve both" %
                            earlier[0].place()))
    for name, kinds in sorted(keys.items()):
        if len(kinds) == 1:
            kind = next(iter(kinds))
            for key, file, at in uses[name]:
                if key != kind:
                    out.append(("key", name, file, at, "named as %s, defined as %s: write %s %s" % (key, kind, kind, name)))
    return out


def repeated(root):
    """Declarations in a .cpp of what another file defines."""
    functions, variables, _, _ = scan(root)
    out = []
    for table in (functions, variables):
        for key, entries in table.items():
            # A _data.inc is part of the file of that name.
            owner = next((e for e in entries if e.defined), None)
            if owner:
                name = key[0] if table is functions else key
                header = next((e.file for e in entries if e.file.endswith(".h")), None)
                out += [(e.place(), name, owner.file, header) for e in entries
                        if not e.defined and e.file.endswith(".cpp") and
                        e.file not in (owner.file, owner.file.replace("_data.inc", ".cpp"))]
    return sorted(out)


def known(root):
    path, rows = root / KNOWN, {}
    if path.exists():
        for row in path.read_text(encoding="utf-8").splitlines():
            if row and not row.startswith("#"):
                kind, name, file, reason = row.split("\t")
                rows[kind, name, file] = reason
    return rows


def check(root):
    rows, seen, bad = known(root), set(), []
    for f in findings(root):
        if f[:3] in rows:
            seen.add(f[:3])
        else:
            bad.append(f)
    return bad, sorted(set(rows) - seen), len(seen)


GOOD = {
    "include/lib.h": 'typedef unsigned int u32;\n#ifdef __cplusplus\nextern "C" {\n#endif\nint LIB_read(void* where, int);\n'
                     '#ifdef __cplusplus\n}\n#endif\n',
    "src/own.h": "class cThing;\nstruct tPair { int A, B; } ;\nu32 hash(const char* text);\nchar* narrow(char*, const unsigned short*, int);\n"
                 "extern int gCount;\nextern float kTable[4][3];\nvoid pick(int);\nint pick(float);\n"
                 "void each(void (*call)(int, char*), int);\nextern cThing* gThing;\n",
    "src/own.cpp": 'class cThing { int A; struct tPair* P; };\n// void hash(const char*);\n#if 0\nint hash(const char* t);\n#endif\n'
                   "unsigned int hash(char const* t)\n{\n    int hash(int);\n    return 0;\n}\n"
                   "char* narrow(char* out, const unsigned short* in, int n) { return out; }\nint gCount = 3;\n"
                   "float kTable[4][3] = { { 1 }, };\nvoid pick(int x) { }\nint pick(float x) { return 0; }\ncThing* gThing;\n"
                   "void each(void (*f)(int n, char* s), int m) { }\nstatic void local() { }\n"
                   "tPair operator+(const tPair& a, const tPair& b) return r { }\nchar kText[] = \"int gCount;\";\n"
                 "tPair& operator+=(tPair& a, int b) { return a; }\nvoid behind()\n{\n    int inner;\n    inner = 0;\n}\n"
                 "const int kSize = 3;\nconst char* gText = 0;\nvoid behind2()\n{\n    int inner;\n    float hash;\n}\n",
    "src/lib.c": "int gState;\nint LIB_read(void* p, int n) { return n; }\nint gState = 1;\n",
    "include/clib.h": 'extern "C" {\nvoid LIB_write(int);\n}\nextern "C" int LIB_open(char*);\n',
    "src/clib.cpp": '#include "clib.h"\nvoid LIB_write(int n)\n{\n}\nint LIB_open(char* name)\n{\n    return 0;\n}\n',
    "src/other.cpp": "static int local() { return 0; }\nstatic int gCount2;\nconst int kSize = 4;\nconst int* const kFirst = 0;\n"
                     "extern int gLater;\nint gLater = 2;\nconst int* const kFirst2 = 0;\nextern char kText[];\ntPair operator+(const tPair&, const tPair&);\n",
}
WRONG = [
    ("return", "hash", "int hash(const char* t);"),
    ("return", "narrow", "void narrow(char* a, const u16* b, int c);\ntypedef unsigned short u16;"),
    ("return", "pick", "int pick(int);"),
    ("return", "each", "int each(void (*)(int, char*), int n);"),
    ("return", "operator+", "int operator+(const tPair& x, const tPair& y);"),
    ("type", "gCount", "extern float gCount;"),
    ("type", "gCount", "extern unsigned int gOther, gCount;"),
    ("type", "kTable", "extern float kTable[4][4];"),
    ("type", "gThing", "extern cThing gThing;"),
    ("linkage", "LIB_read", "int LIB_read(void*, int);"),
    ("linkage", "hash", 'extern "C" u32 hash(const char* t);'),
    ("linkage", "LIB_write", "void LIB_write(int);"),
    ("return", "behind", "int behind();"),
    ("twice", "gNew", "int gNew;\nint gNew = 0;"),
    ("twice", "gNew", "#ifdef SKIP_ASM\nint gNew;\n#endif\nint gNew = 0;"),
    ("twice", "gNew", "#ifdef SKIP_ASM\nint gNew;\n#endif\n#if defined(SKIP_ASM)\nint gNew = 0;\n#endif"),
    ("twice", "gCount", "int gCount;"),
    ("twice", "gText", "const char* gText;"),
    ("builds", "gNew", "#ifdef SKIP_ASM\nint gNew;\n#endif\n#ifndef SKIP_ASM\nint gNew = 0;\n#endif"),
    ("builds", "gNew", "#ifndef SKIP_ASM\nint gNew[2];\n#else\nint gNew[2] = { 0 };\n#endif"),
    ("key", "cThing", "struct cThing;"),
    ("key", "tPair", "void use(class tPair* p);"),
]


def selftest():
    """Every wrong declaration must be found, by itself, and the right ones must not."""
    failed = 0
    with tempfile.TemporaryDirectory() as folder:
        root = Path(folder)
        for name, text in GOOD.items():
            (root / name).parent.mkdir(parents=True, exist_ok=True)
            (root / name).write_text(text)
        got = findings(root)
        if got:
            failed += 1
            print("SELFTEST: a right declaration is reported:", *got, sep="\n    ")
        extra = root / "src/extra.cpp"
        for kind, name, text in WRONG:
            extra.write_text(text + "\n")
            got = [f[:3] for f in findings(root)]
            # Of two definitions the later file's is reported.
            if got not in ([(kind, name, "src/extra.cpp")], [(kind, name, "src/own.cpp")] if kind == "twice" else None):
                failed += 1
                print("SELFTEST: %r gives %s, not one finding of kind %s for %s" % (text, got, kind, name))
    print("self-test: %d wrong declarations planted, %d failure(s)" % (len(WRONG), failed))
    return 1 if failed else 0


def main():
    if sys.argv[1:] == ["--selftest"]:
        return selftest()
    if sys.argv[1:] == ["--repeated"]:
        rows = repeated(ROOT)
        for place, name, owner, header in rows:
            print("%s  %s, defined in %s%s" % (place, name, owner, ", declared in %s" % header if header else ", in no header"))
        print("%d declaration(s) in a .cpp of what another file defines, %d of them in no header" %
              (len(rows), sum(1 for r in rows if not r[3])))
        return 0
    if sys.argv[1:]:
        print(__doc__)
        return 2
    bad, stale, accepted = check(ROOT)
    for kind, name, file, line, text in bad:
        print("%-8s %s  %s:%d: %s" % (kind.upper(), name, file, line, text))
    for row in stale:
        print("GONE     %s  %s: the row in %s doesn't occur any more" % (row[1], row[2], KNOWN))
    count = {k: sum(1 for f in bad if f[0] == k) for k in KINDS}
    print("%d declaration(s) differ from their definition (%s), %d known with a reason, %d row(s) out of date" %
          (len(bad), ", ".join("%s %d" % (k, count[k]) for k in KINDS), accepted, len(stale)))
    return 1 if bad or stale else 0


if __name__ == "__main__":
    sys.exit(main())
