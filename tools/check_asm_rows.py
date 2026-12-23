#!/usr/bin/env python3
"""Check that every function with inline asm under src/ has a row in doc/evidence/handwritten_asm.tsv.

Inline asm is only for code that is hand-written asm in retail too, and the row gives the evidence for that. The shared
headers that the style guide allows it in are exempt. The asm of an inline helper belongs to the functions of the same file that
call it: each of them needs a row. Asm outside any function has to define functions of its own (`.ent <name>`), and each of
those needs a row. A row counts for a function of its own unit only, and asm in a macro never has one.

    python3 tools/check_asm_rows.py [root]      root: another checkout to look at, default this one
    python3 tools/check_asm_rows.py --selftest  check that planted asm without a row is found

Prints each asm statement without a row, and exits non-zero if there is any.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ROWS = os.path.join("doc", "evidence", "handwritten_asm.tsv")
ALLOWED = {"math/eamath.h", "math/vector.h", "math/matrix.h", "math/vu0micro.h"}        # and include/eeasm.h
# Comments, literals and preprocessor lines, which can hold the word or a brace of their own
SKIPPED = re.compile(r"//[^\n]*|/\*.*?\*/|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'|^[ \t]*#(?:\\\n|[^\n])*", re.S | re.M)
ASM = r"\b(?:asm|__asm|__asm__)\b"
TOKEN = re.compile(r"[{};]|" + ASM)
FUNCTION = re.compile(r"((?:\w+\s*::\s*)*[~\w]+)\s*\([^{};]*\)\s*(?:const\s*)?(?::[^{};]*)?$")
CLASS = re.compile(r"\b(?:class|struct)\s+(\w+)[^;{}()]*$")
STATEMENTS = {"if", "for", "while", "switch", "catch"}


def read(text):
    """([(line, function or macro name, None outside both)] of the asm statements, {function: its body}, {helpers}) of a file"""
    out = []

    def skip(m):
        s = m.group()
        if s.lstrip().startswith("#define") and re.search(ASM, s):
            out.append((text.count("\n", 0, m.start()) + 1, "macro " + s.split()[1].split("(")[0]))
        return "\n" * s.count("\n") + ('""' if s[0] == '"' else "")

    text = SKIPPED.sub(skip, text)
    bodies, helpers, blocks, start = {}, set(), [], 0
    for m in TOKEN.finditer(text):
        if m.group() == "{":
            head = text[start:m.start()].strip()
            found = FUNCTION.search(head)
            name = re.sub(r"\s", "", found.group(1)) if found and found.group(1) not in STATEMENTS else None
            inside = next((c for _, _, c in reversed(blocks) if c), None)
            if name and inside and "::" not in name:
                name = f"{inside}::{name}"
            outer = CLASS.search(head)
            if name and re.search(r"\b(?:inline|static)\b", head):
                helpers.add(name)
            blocks.append((name, m.end(), outer.group(1) if outer and not name else None))
        elif m.group() == "}" and blocks:
            name, begin, _ = blocks.pop()
            if name:
                bodies[name] = bodies.get(name, "") + text[begin:m.start()]
        elif m.group() not in "{};":
            out.append((text.count("\n", 0, m.start()) + 1, next((name for name, _, _ in blocks if name), None)))
            continue
        start = m.end()
    return out, bodies, helpers


def is_row(symbol, function):
    """Whether a symbol is the function, by name and class (the arguments aren't compared)"""
    scope, _, name = function.rpartition("::")
    if name.startswith("~"):
        return symbol == f"_$_{len(scope)}{scope}"
    if not scope:
        return symbol == name or symbol.startswith(name + "__F")
    scope = scope.split("::")[-1]
    start = "" if name == scope else name
    return re.match(rf"{re.escape(start)}__C?(?:Q\d(?:\d+\w+?)?)?{len(scope)}{scope}", symbol) is not None


def has_row(function, names, bodies, helpers, seen=()):
    """Whether a function has a row or, for a helper, all the functions that call it do"""
    if not function or function in seen:
        return False
    if any(is_row(n, function) for n in names):
        return True
    call = re.compile(rf"(?<!\w){re.escape(function.split("::")[-1])}\s*\(")
    callers = [f for f, body in bodies.items() if f != function and call.search(body)] if function in helpers else []
    return bool(callers) and all(has_row(f, names, bodies, helpers, (*seen, function)) for f in callers)


def missing(text, names):
    """(number of asm statements, [(line, function)] of those without a row) of a file"""
    found, bodies, helpers = read(text)
    lines, out = text.split("\n"), []
    for line, function in found:
        if function:
            out += [(line, function)] if not has_row(function, names, bodies, helpers) else []
        else:                                                   # up to the end of the statement, a line that ends in );
            end = next((i for i in range(line - 1, len(lines)) if lines[i].rstrip().endswith(");")), len(lines))
            defined = re.findall(r"\.ent\s+([^\s\\\",;]+)", "\n".join(lines[line - 1:end + 1]))
            out += [(line, name) for name in defined if name not in names] if defined else [(line, None)]
    return len(found), out


def rows(root):
    """{unit: names} from the evidence table"""
    out = {}
    path = os.path.join(root, ROWS)
    if os.path.exists(path):
        for line in open(path, encoding="utf-8").read().splitlines()[1:]:
            fields = line.split("\t")
            if len(fields) > 2:
                out.setdefault(fields[2], set()).add(fields[1])
    return out


def selftest():
    asm = '__asm__ volatile("{ // nop");'
    cases = [("void f(int a) { %s }", {"f__Fi"}, 0), ("void f(int a) { %s }", {"g"}, 1), ("void f(int a) { %s }", {"ff"}, 1),
             ("void c::f(int a) const { if (a) { %s } }", {"f__C1ci"}, 0), ("void c::f() { %s }", {"f__1d"}, 1),
             ("void f() { %s }", {"f__1d"}, 1), ("c::~c() { %s }", {"_$_1c"}, 0), ("struct c { void f() { %s } };", {"f__1c"}, 0), ("%s", {"f"}, 1), ("#define F %s", {"F"}, 1),
             ("static inline void h() { %s }\nvoid f() { h(); }", {"f"}, 0),
             ("static inline void h() { %s }\nvoid f() { h(); }\nvoid g() { h(); }", {"f"}, 1),
             ("static inline void h() { %s }", {"f"}, 1), ("void h() { %s }\nvoid f() { h(); }", {"f"}, 1),
             ("void f() { } // %s", set(), 0)]
    top = '__asm__(".text\\n"\n ".ent f__Fi\\n"\n "f__Fi: jr $31\\n");\nvoid g() { }'
    cases += [(top + "%.0s", {"f__Fi"}, 0), (top + "%.0s", {"g"}, 1), (top + "%.0s", {"f"}, 1)]
    bad = [text for text, names, count in cases if len(missing(text % asm, names)[1]) != count]
    print(f"{len(cases)} cases, {len(bad)} wrong", *bad, sep="\n  ")
    return 1 if bad else 0


def main():
    if "--selftest" in sys.argv:
        return selftest()
    root = sys.argv[1] if len(sys.argv) > 1 else ROOT
    known, count, bad = rows(root), 0, 0
    src = os.path.join(root, "src")
    for folder, _, files in sorted(os.walk(src)):
        for file in sorted(files):
            path = os.path.relpath(os.path.join(folder, file), src).replace(os.sep, "/")
            if not file.endswith((".cpp", ".c", ".h")) or path in ALLOWED:
                continue
            text = open(os.path.join(folder, file), encoding="utf-8").read()
            found, without = missing(text, known.get(os.path.splitext(path)[0], ()))
            count += found
            bad += len(without)
            for line, function in without:
                print(f"src/{path}:{line}: asm in {function or 'no function'} without a row in {ROWS}")
    print(f"{count} asm statements in src/ outside the shared math headers, {bad} without a row")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
