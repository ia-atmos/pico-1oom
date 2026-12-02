# Converts the table game_num_id_tbl of c/src/game/game_nump.c into Atmos:
# each item has accessors `get(i)` and `put(i, v)` of its variable (C has
# a pointer and the step between the elements). It replaces the part of
# src/game/game_nump.atm between the lines BEGIN and END of the table.
# usage: python3 tools/game_nump.py c/src/game/game_nump.c src/game/game_nump.atm
import re, sys
from atmmod import to_module

# The Atmos written uses the idiom of the index (atmos-lang#131): `t@k`,
# `t@0`, `t@:x`; `t@(e)` only for an expression or a keyword.
def atidx(s):
    import re as _re
    return _re.sub(r'@\(([A-Za-z_][A-Za-z_0-9]*|[0-9]+|:[A-Za-z_][\w.]*)\)',
                   lambda m: m.group(0) if m.group(1) in ('true', 'false', 'nil', 'task', 'pub') else '@' + m.group(1), s)
src = re.sub(r'/\*.*?\*/', '', open(sys.argv[1]).read(), flags=re.S)
body = src[src.index('game_num_id_tbl[] = {'):]
body = body[:body.index('DEFNUMEND')]

def aexpr(c):
    # C lvalue expression -> Atmos: a[b][c] -> a@(b)@(c)
    c = re.sub(r'\bgame_num_(\w+)', r'game_num.\1', c.strip())    # the table game_num
    return re.sub(r'\[([^\]]*)\]', r'@(\1)', c)

def ntype(t):
    t = t.strip()
    if t.startswith('NUMTYPE_GUESS('):
        return 'NUMTYPE_U32'    # the enums of ship parts: 4 bytes (gcc)
    return t

out = []
for m in re.finditer(r'(DEFNUMITEMLSTBL|DEFNUMITEMLTBLL|DEFNUMITEMLTBL|DEFNUMITEML|DEFNUMITEM)\((.*?)\),\s*\n', body):
    kind, args = m.group(1), m.group(2)
    a = []
    depth, cur = 0, ''
    for ch in args:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ',' and depth == 0:
            a.append(cur.strip()); cur = ''
        else:
            cur += ch
    a.append(cur.strip())
    if kind == 'DEFNUMITEMLSTBL':
        nid, name, field, t, vmin, vmax = a
        tbl = aexpr(name)
        f = aexpr(field)
        get = '\\{ %s@it.%s }' % (tbl, f)
        put = '\\(i, v) { set %s@(i).%s = v }' % (tbl, f)
        size = '#%s' % tbl
    elif kind == 'DEFNUMITEMLTBL':
        nid, name, t, vmin, vmax = a
        tbl = aexpr(name)
        get = '\\{ %s@it }' % tbl
        put = '\\(i, v) { set %s@(i) = v }' % tbl
        size = '#%s' % tbl
    elif kind == 'DEFNUMITEMLTBLL':
        nid, t, vmin, vmax = a
        tbl = 'game_num.' + nid
        get = '\\{ %s@it }' % tbl
        put = '\\(i, v) { set %s@(i) = v }' % tbl
        size = '#%s' % tbl
    else:
        if kind == 'DEFNUMITEML':
            nid, t, vmin, vmax = a
            var = 'game_num.' + nid
        else:
            nid, name, t, vmin, vmax = a
            var = aexpr(name)
        get = '\\{ %s }' % var
        put = '\\(i, v) { set %s = v }' % var
        size = '1'
    out.append('    numtbl_s("%s", %s, %s, %s, %s,\n        %s,\n        %s),' % (nid, ntype(t), size, vmin, vmax, get, put))

atm = open(sys.argv[2]).read()
b = atm.index(';; BEGIN game_num_id_tbl')
e = atm.index(';; END game_num_id_tbl')
b = atm.index('\n', b) + 1
region = to_module(sys.argv[2], 'pin game_num_id_tbl = [\n' + '\n'.join(out) + '\n]\n', frag=True)
atm = atm[:b] + region + atm[e:]
open(sys.argv[2], 'w').write(atidx(atm))
print(len(out), 'items', file=sys.stderr)
