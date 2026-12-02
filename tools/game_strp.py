# Converts the table game_str_id_tbl of c/src/game/game_strp.c into Atmos:
# each item has accessors `get(i)` and `put(i, s)` of its string (C has a
# pointer to the `const char *`). It replaces the part of
# src/game/game_strp.atm between the lines BEGIN and END of the table.
# usage: python3 tools/game_strp.py c/src/game/game_strp.c src/game/game_strp.atm
import re, sys
from atmmod import to_module

# The Atmos written uses the idiom of the index (atmos-lang#131): `t@k`,
# `t@0`, `t@:x`; `t@(e)` only for an expression or a keyword.
def atidx(s):
    import re as _re
    return _re.sub(r'@\(([A-Za-z_][A-Za-z_0-9]*|[0-9]+|:[A-Za-z_][\w.]*)\)',
                   lambda m: m.group(0) if m.group(1) in ('true', 'false', 'nil', 'task', 'pub') else '@' + m.group(1), s)
src = re.sub(r'/\*.*?\*/', '', open(sys.argv[1]).read(), flags=re.S)
body = src[src.index('game_str_id_tbl[] = {'):]
body = body[:body.index('DEFSTREND')]
out = []
for kind, name in re.findall(r'(DEFSTRITEMTBL|DEFSTRITEM)\((\w+)\)', body):
    v = 'game_str_' + name
    if kind == 'DEFSTRITEMTBL':
        out.append('    strtbl_s("%s", #%s, \\{ %s@it }, \\(i, s) { set %s@(i) = s }),' % (name, v, v, v))
    else:
        out.append('    strtbl_s("%s", 1, \\{ %s }, \\(i, s) { set %s = s }),' % (name, v, v))
atm = open(sys.argv[2]).read()
b = atm.index(';; BEGIN game_str_id_tbl')
e = atm.index(';; END game_str_id_tbl')
b = atm.index('\n', b) + 1
region = to_module(sys.argv[2], 'pin game_str_id_tbl = [\n' + '\n'.join(out) + '\n]\n', frag=True)
atm = atm[:b] + region + atm[e:]
open(sys.argv[2], 'w').write(atidx(atm))
print(len(out), 'items', file=sys.stderr)
