# #27: removes the conversions to the widths of C (`ctypes.u16(e)` becomes
# `e`, or `(e)` where an operator is next to it) from the files given.
#   python3 tools/unwidth.py FILE[:LINE,LINE...] ...
# With :LINES, only the conversions on those lines.
import re, sys

CALL = re.compile(r'ctypes\.(u8|u16|u32|i8|i16|i32)\(')
ATOM = re.compile(r'^-?[A-Za-z_0-9.@]*(\([^()]*\))?([.@][A-Za-z_0-9]+|@\([^()]*\))*$')

def close(s, i):
    """The index of the `)` that closes the `(` at i."""
    d = 0
    q = None
    while i < len(s):
        c = s[i]
        if q:
            if c == '\\':
                i += 1
            elif c == q:
                q = None
        elif c in '"\'`':
            q = c
        elif c == '(':
            d += 1
        elif c == ')':
            d -= 1
            if d == 0:
                return i
        i += 1
    raise ValueError('unbalanced')

def bare_ok(s, a, b):
    before = s[:a].rstrip(' \t')
    after = s[b + 1:].lstrip(' \t')
    lb = before.endswith(('=', '(', ',', '[', '=>')) or re.search(r'(^|\s)(return|set\s+\S+\s*=|val\s+\S+\s*=|var\s+\S+\s*=)$', before) is not None or before.endswith('\n') or before == ''
    la = after[:1] in (')', ']', ',', '\n', '') or after.startswith(('=>', ';;', '{'))
    return lb and la

def unwidth(s, lines=None):
    n = 0
    pos = 0
    while True:
        m = CALL.search(s, pos)
        if not m:
            return s, n
        a = m.start()
        line = s.count('\n', 0, a) + 1
        o = m.end() - 1
        b = close(s, o)
        if lines is not None and line not in lines:
            pos = m.end()
            continue
        inner = s[o + 1:b]
        if '\n' in inner:
            pos = m.end()
            continue
        if ATOM.match(inner.strip()) or bare_ok(s, a, b):
            rep = inner.strip()
        else:
            rep = '(' + inner.strip() + ')'
        s = s[:a] + rep + s[b + 1:]
        n += 1
        pos = a

total = 0
for arg in sys.argv[1:]:
    f, _, ls = arg.partition(':')
    lines = set(int(x) for x in ls.split(',')) if ls else None
    s = open(f).read()
    s, n = unwidth(s, lines)
    open(f, 'w').write(s)
    print(f, n)
    total += n
print('total', total)
