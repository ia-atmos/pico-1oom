# One-time conversion of the port from `include` to closed modules
# (`val x = import "x.atm"`, pico-1oom#36), with short names (#37): each
# module loses its own prefix (`game_tech_start_next` is `tech.start_next`),
# every name of another module is written with that module in front, a
# `var` that another file reads or sets is a field of the table of its
# module, and each module ends with the table of what it exports.
#   python3 tools/modules.py ROOT [--check]
# ROOT: the root of the repository (src/, tst/). With --check, it only
# prints the plan (aliases, renames, ambiguities, cycles).
import re, os, sys, collections

import json
ROOT = sys.argv[1]
CHECK = '--check' in sys.argv
def argval(k):
    return sys.argv[sys.argv.index(k) + 1] if k in sys.argv else None
DUMP = argval('--dump-map')     # write the map of the conversion
ONE = argval('--one')           # convert one file (stdin, the old form) with the map
FRAG = '--frag' in sys.argv     # with --one: a part of the file, only its names
MAPPATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'modules-map.json')

KEYWORDS = set('''true false nil task tasks pub func val var pin set loop if ifs match
else return break skip until while throw catch spawn await emit mute par
watching do escape defer test include import where it in on and or not new'''.split())
BUILTINS = set('''print io string math vector iter os X type tostring tonumber
_G error next pairs assert require select table load coroutine'''.split())

# ---------------------------------------------------------------------------
# Lexing: the spans of code (outside strings, comments and natives), and the
# identifiers in them, with their context.

TOK = re.compile(r'[A-Za-z_][A-Za-z_0-9]*')

def code_spans(s):
    """Yields (start, end) of the parts of s that are code."""
    i = 0
    n = len(s)
    start = 0
    while i < n:
        c = s[i]
        if c == '"':
            yield (start, i)
            i += 1
            while i < n and s[i] != '"':
                i += 2 if s[i] == '\\' else 1
            i += 1
            start = i
        elif s.startswith(';;', i):
            yield (start, i)
            j = s.find('\n', i)
            i = n if j < 0 else j
            start = i
        elif s.startswith('```', i):
            yield (start, i)
            j = s.find('```', i + 3)
            i = n if j < 0 else j + 3
            start = i
        elif c == '`':
            yield (start, i)
            j = s.find('`', i + 1)
            i = n if j < 0 else j + 1
            start = i
        else:
            i += 1
    yield (start, n)

class Ident:
    __slots__ = ('name', 'pos', 'kind', 'col0', 'after_at')

def idents(s):
    """The identifiers of the code of s: kind is 'ref', 'field' (after '.'),
    'tag' (after ':'), 'key' (a key `k =` in a table constructor)."""
    out = []
    # bracket stack over the whole code
    stack = []
    spans = list(code_spans(s))
    for a, b in spans:
        i = a
        while i < b:
            c = s[i]
            if c in '([{':
                stack.append(c)
                i += 1
                continue
            if c in ')]}':
                if stack:
                    stack.pop()
                i += 1
                continue
            if c.isdigit():
                m = re.match(r'[0-9][0-9A-Za-z_.]*', s[i:b])
                i += len(m.group(0))
                continue
            m = TOK.match(s, i, b)
            if not m:
                i += 1
                continue
            name = m.group(0)
            j = i - 1
            while j >= 0 and s[j] in ' \t':
                j -= 1
            prev = s[j] if j >= 0 else '\n'
            k = m.end()
            while k < len(s) and s[k] in ' \t':
                k += 1
            nxt = s[k:k + 2]
            it = Ident()
            it.name = name
            it.pos = i
            it.after_at = (prev == '@') and (j == i - 1)
            line_start = s.rfind('\n', 0, i) + 1
            it.col0 = (line_start == i)
            if prev == '.' and not s[j - 1:j + 1] == '..':
                it.kind = 'field'
            elif prev == ':' and j == i - 1:
                it.kind = 'tag'
            elif nxt[:1] == '=' and nxt not in ('==', '=>') and stack and stack[-1] == '[':
                it.kind = 'key'
            else:
                it.kind = 'ref'
            out.append(it)
            i = m.end()
    return out

# ---------------------------------------------------------------------------
# The files.

def rel(p):
    return os.path.relpath(p, ROOT)

files = []
for d in ('src', 'tst'):
    for dp, dn, fn in os.walk(os.path.join(ROOT, d)):
        for f in fn:
            if f.endswith('.atm'):
                files.append(rel(os.path.join(dp, f)))
files.sort()
if ONE:
    files = [ONE]
    text = {ONE: sys.stdin.read()}
else:
    text = {f: open(os.path.join(ROOT, f)).read() for f in files}

# names changed first, as they collide with an alias (only their uses as
# names, not fields, keys or tags)
PRE = {
    'src/game/game_main.atm': [('game', 'game_state')],
    'tst/state.atm': [('types', 'stypes')],
    'src/game/game_audience.atm': [('techs', 'tbl_tech')],
    'src/game/game_save.atm': [('planets', 'num_planets')],
    'src/game/game_spy.atm': [('spies', 'num_spies')],
    'src/lbx.atm': [('lbx', 'lb')],
}
for f, pairs in PRE.items():
    if f not in text:
        continue
    for a, b in pairs:
        ss = text[f]
        for it in reversed([it for it in idents(ss) if it.kind == 'ref' and it.name == a]):
            ss = ss[:it.pos] + b + ss[it.pos + len(a):]
        text[f] = ss

INC = re.compile(r'^include "([^"]+)"[ \t]*\n', re.M)
includes = {}
for f in files:
    includes[f] = [os.path.normpath(os.path.join(os.path.dirname(f), p)) for p in INC.findall(text[f])]
included = set(x for f in files for x in includes[f])
modules = [f for f in files if f in included]
programs = [f for f in files if f not in included]

TOP = re.compile(r'^(func|val|var|pin|task)\s+([A-Za-z_]\w*)', re.M)
tops = {}           # file -> {name: kind}
for f in files:
    tops[f] = {}
    for kind, name in TOP.findall(text[f]):
        tops[f][name] = kind
owner = {}
for f in modules:
    for n in tops[f]:
        if n in owner:
            print('DUPLICATE', n, owner[n], f)
        owner[n] = f

LOCALDECL = re.compile(r'^[ \t]+(?:val|var|pin)\s+(?:func\s+)?([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)', re.M)
PARAMS = re.compile(r'(?:func|task)\s*[A-Za-z_]*\w*\s*\(([^)]*)\)')
LPARAMS = re.compile(r'\\\(([^)]*)\)')
LONE = re.compile(r'\\([A-Za-z_]\w*)\s*\{')
LOOPV = re.compile(r'\bloop\s+([A-Za-z_]\w*)(?:\s*,\s*([A-Za-z_]\w*))?\s+(?:in|on|\{)')
def code_only(s):
    return ''.join(s[a:b] if True else '' for a, b in code_spans(s))
locals_ = {}
for f in files:
    s = ''.join(text[f][a:b] for a, b in code_spans(text[f]))
    L = set()
    for m in LOCALDECL.findall(s):
        L |= set(x.strip() for x in m.split(','))
    for p in PARAMS.findall(s) + LPARAMS.findall(s):
        L |= set(x.strip().replace('pin ', '').strip() for x in p.split(',') if x.strip() and x.strip() != '...')
    L |= set(LONE.findall(s))
    for a, b in LOOPV.findall(s):
        L.add(a)
        if b:
            L.add(b)
    if '\\{' in s:
        L.add('it')
    locals_[f] = L

# ---------------------------------------------------------------------------
# The aliases and the short names.

# aliases that would collide with the names of locals in common use
ALIAS = {
    'src/os/unix/os.atm': 'unix',          # `os` is the library of Atmos
    'src/game/game_num.atm': 'numbers',
    'src/game/game_str.atm': 'strings',
    'src/game/game_planet.atm': 'planets',
    'src/game/game_tech.atm': 'techs',
    'src/game/game_spy.atm': 'spies',
    'src/comp.atm': 'cmp',
    'src/game/game_opt.atm': 'game_opt',
    'src/game/game_new.atm': 'newgame',  # `new` is reserved
    'tst/gamedump.atm': 'dump',          # its function is gamedump
}

# modules whose value is one table of theirs (with their other exports in it)
TABLEMOD = {
    'src/game/game_num.atm': 'game_num',
    'src/game/game_opt.atm': 'game_opt',
}

def alias_of(f):
    b = os.path.splitext(os.path.basename(f))[0]
    if f in ALIAS:
        return ALIAS[f]
    if f.startswith('src/game/game_'):
        return b[len('game_'):]
    return b

def prefixes_of(f):
    b = os.path.splitext(os.path.basename(f))[0]
    lo, up = [], []
    if f.startswith('src/game/game'):
        parts = b.split('_')
        lo = ['_'.join(parts[:k]) + '_' for k in range(len(parts), 0, -1)]
        up = ['_'.join(parts[:k]).upper() + '_' for k in range(len(parts), 1, -1)]
        if b == 'game_strp':
            lo = ['game_str_', 'game_']
        if b == 'game_nump':
            lo = ['game_num_', 'game_']
        if b == 'game_str_shipnames':
            lo = ['game_str_', 'game_']
    elif f.startswith('src/ui/cmdline/ui'):
        x = b[2:]
        lo = ['ui_cmd_%s_' % x, 'ui_%s_' % x, 'ui_cmd_', 'ui_']
        up = ['UI_%s_' % x.upper()]
    elif f == 'src/ui.atm':
        lo, up = ['ui_'], ['UI_']
    elif f == 'src/lbx.atm':
        lo, up = ['lbxfile_', 'lbx_'], ['LBX_']
    elif f == 'src/util_math.atm':
        lo = ['util_math_', 'util_']
    elif f in ('src/options.atm', 'src/optionsdefs.atm'):
        lo = ['options_', 'opt_']
    elif f == 'src/cfgdefs.atm':
        up = ['CFG_']
    elif f == 'src/boolvec.atm':
        up = ['BOOLVEC_']
    elif f == 'src/hw/nop/hwnop.atm':
        lo = ['hw_']
    elif f == 'src/os/unix/os.atm':
        lo = ['os_']
    elif f.startswith('src/'):
        lo = [b + '_']
        up = [b.upper() + '_']
    return lo, up

VALID = re.compile(r'^[A-Za-z][A-Za-z0-9_]*$')
short = {}          # (file, name) -> short
for f in modules:
    lo, up = prefixes_of(f)
    names = list(tops[f])
    cand = {}
    for n in names:
        s = n
        for p in (up if n[:1].isupper() else lo):
            if n.startswith(p) and len(n) > len(p):
                s = n[len(p):]
                break
        if (not VALID.match(s)) or s in KEYWORDS or s in BUILTINS or (s != n and s in locals_[f]):
            s = n
        cand[n] = s
    cnt = collections.Counter(cand.values())
    for n in names:
        s = cand[n]
        if cnt[s] > 1 or (s != n and s in tops[f] and cand[s] == s):
            s = n
        short[(f, n)] = s

alias = {f: alias_of(f) for f in modules}

# ---------------------------------------------------------------------------
# Uses: for each file, the names of other modules that it refers to.

ids = {f: idents(text[f]) for f in files}
uses = collections.defaultdict(set)     # file -> set of modules
ambig = []
for f in files:
    for it in ids[f]:
        if it.kind != 'ref' or it.name not in owner:
            continue
        o = owner[it.name]
        if o == f:
            continue
        if it.name in locals_[f] or it.name in tops[f]:
            ambig.append((f, it.name))
            continue
        uses[f].add(o)

# vars of a module read or written by another file: fields of its table
shared = collections.defaultdict(set)
for f in files:
    for it in ids[f]:
        if it.kind == 'ref' and it.name in owner and owner[it.name] != f \
           and tops[owner[it.name]].get(it.name) == 'var' and (f, it.name) not in ambig:
            shared[owner[it.name]].add(it.name)

# cycles
def find_cycle():
    color = {}
    path = []
    def dfs(v):
        color[v] = 1
        path.append(v)
        for w in sorted(uses[v]):
            if color.get(w) == 1:
                return path[path.index(w):] + [w]
            if w not in color:
                r = dfs(w)
                if r:
                    return r
        color[v] = 2
        path.pop()
        return None
    for v in files:
        if v not in color:
            r = dfs(v)
            if r:
                return r
    return None

# alias collisions: an alias that the file declares as a name
coll = []
for f in files:
    for o in uses[f]:
        a = alias[o]
        if a in tops[f] or a in locals_[f] or a in KEYWORDS or a in BUILTINS:
            coll.append((f, a, o))

# a module that does something at its top (as setting the hooks of the
# interface) is imported for that, even with no name used
SIDE = re.compile(r'^(set |[A-Za-z_]\w*(?:\.\w+)*\()', re.M)
def has_side_effects(m):
    if m not in text:       # one file: the imports come from the map
        return False
    c = ''.join(text[m][a:b] for a, b in code_spans(text[m]))
    return bool(SIDE.search(c))

imports = {}
for f in files:
    imp = set(uses[f])
    for m in includes[f]:
        if m not in imp and has_side_effects(m):
            imp.add(m)
    imports[f] = imp

exported = collections.defaultdict(set)     # module -> names used by others
for f in files:
    for it in ids[f]:
        if it.kind == 'ref' and it.name in owner and owner[it.name] != f and (f, it.name) not in ambig:
            exported[owner[it.name]].add(it.name)

# a short name may not be the alias of a module imported there (nor its own)
for f in modules:
    taken = set(alias[m] for m in imports[f]) | {alias[f]}
    for n in tops[f]:
        if short[(f, n)] != n and short[(f, n)] in taken:
            short[(f, n)] = n

for f in modules:
    a = alias[f]
    if f not in TABLEMOD and (a in locals_[f] or a in tops[f]):
        coll.append((f, a, 'self'))

if CHECK:
    print('modules', len(modules), 'programs', programs)
    print('renamed', sum(1 for k, v in short.items() if k[1] != v))
    print('shared vars', {alias[k]: sorted(v) for k, v in shared.items()})
    print('ambiguous (name of another module, also local here):', len(ambig))
    for x in sorted(set(ambig))[:60]:
        print('  ', x)
    print('alias collisions:', sorted(set(coll)))
    print('cycle:', find_cycle())
    sys.exit(0)

if ONE:
    M = json.load(open(MAPPATH))
    owner = M['owner']
    alias = M['alias']
    modules = M['modules']
    short = {tuple(k.split('|')): v for k, v in M['short'].items()}
    shared = collections.defaultdict(set, {k: set(v) for k, v in M['shared'].items()})
    exported = collections.defaultdict(set, {k: set(v) for k, v in M['exported'].items()})
    imports = {ONE: set(M['imports'][ONE])}
    uses = collections.defaultdict(set, {ONE: set(M['uses'][ONE])})
    ambig = [tuple(x) for x in M['ambig']]
    tops[ONE] = dict((n, k) for k, n in TOP.findall(text[ONE]))
elif DUMP:
    json.dump({
        'owner': owner, 'alias': alias, 'modules': modules,
        'short': {'%s|%s' % k: v for k, v in short.items()},
        'shared': {k: sorted(v) for k, v in shared.items()},
        'exported': {k: sorted(v) for k, v in exported.items()},
        'imports': {k: sorted(v) for k, v in imports.items()},
        'uses': {k: sorted(v) for k, v in uses.items()},
        'ambig': sorted(set(ambig)),
    }, open(DUMP, 'w'), indent=0, sort_keys=True)
    sys.exit(0)

# ---------------------------------------------------------------------------
# The rewrite.

def relpath(frm, to):
    return os.path.relpath(to, os.path.dirname(frm))

def rewrite(f):
    s = text[f]
    edits = []      # (start, end, new)
    ismod = f in modules
    mine = tops[f] if ismod else {}
    for it in ids[f]:
        if it.kind != 'ref':
            continue
        n = it.name
        new = None
        if ismod and n in mine:
            sh = n if TABLEMOD.get(f) == n else short[(f, n)]
            if n in shared[f]:
                new = alias[f] + '.' + sh
                # `var n = init` at the top: `set alias.sh = init`
                ls = s.rfind('\n', 0, it.pos) + 1
                head = s[ls:it.pos]
                if head == 'var ':
                    edits.append((ls, it.pos + len(n), 'set ' + new))
                    continue
            elif sh != n:
                new = sh

        elif n in owner and owner[n] != f and (f, n) not in ambig:
            o = owner[n]
            if TABLEMOD.get(o) == n:
                new = alias[o]
            else:
                new = alias[o] + '.' + short[(o, n)]
        if new is not None:
            if it.after_at and '.' in new:
                new = '(' + new + ')'
            edits.append((it.pos, it.pos + len(n), new))
    edits.sort()
    out = []
    last = 0
    for a, b, new in edits:
        assert a >= last, (f, a, last, new)
        out.append(s[last:a])
        out.append(new)
        last = b
    out.append(s[last:])
    s = ''.join(out)
    if FRAG:
        return s
    # the includes go; the imports come after the comments of the head
    first = INC.search(s)
    MARK = '\x00IMPORTS\x00'
    if first:
        s = s[:first.start()] + MARK + '\n' + s[first.start():]
    s = INC.sub('', s)
    lines = s.split('\n')
    if MARK in lines:
        k = lines.index(MARK)
        lines.pop(k)
    else:
        k = 0
        while k < len(lines) and lines[k].startswith(';;'):
            k += 1
    imp = []
    for m in sorted(imports[f], key=lambda m: alias[m]):
        p = relpath(f, m)
        if m in uses[f]:
            imp.append('val %s = import "%s"' % (alias[m], p))
        else:
            imp.append('import "%s"' % p)
    head = lines[:k]
    body = lines[k:]
    while body and body[0].strip() == '':
        body.pop(0)
    block = ([''] if head else []) + imp
    if ismod and f not in TABLEMOD:
        # the table of the module, pinned at its top: its shared state, then
        # what it exports (a table stored in it is pinned there, so that a
        # `pin` of a function elsewhere does not adopt it)
        block += ['', 'pin %s = []' % alias[f]]
    s = '\n'.join(head + block + [''] + body).rstrip('\n') + '\n'
    s = re.sub(r'\n{3,}', '\n\n', s)
    if ismod and f in TABLEMOD:
        t = TABLEMOD[f]
        exp = sorted(short[(f, n)] for n in exported[f] if n not in shared[f] and n != t)
        if exp:
            s += '\nset %s ++= [\n%s,\n]\n' % (t, ',\n'.join('    %s = %s' % (x, x) for x in exp))
        s += t + '\n'
    elif ismod:
        exp = sorted(short[(f, n)] for n in exported[f] if n not in shared[f])
        ent = ',\n'.join('    %s = %s' % (x, x) for x in exp)
        if exp:
            s += '\nset %s ++= [\n%s,\n]\n' % (alias[f], ent)
        s += alias[f] + '\n'
    return s

if ONE:
    sys.stdout.write(rewrite(ONE))
    sys.exit(0)

cyc = find_cycle()
if cyc:
    sys.exit('cycle: %s' % cyc)
if coll:
    sys.exit('alias collisions: %s' % sorted(set(coll)))
for f in files:
    open(os.path.join(ROOT, f), 'w').write(rewrite(f))
print('rewritten', len(files), 'files')
