# The Atmos that a converter of tools/ writes, in the form from before the
# modules, made a module of the port (tools/modules.py --one, with the map
# of the conversion, tools/modules-map.json).
import os, re, subprocess, sys

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)

def to_module(path, text, frag=False):
    """`text`, the old form of the file `path` (or of a part of it, with
    `frag`), as a module."""
    p = os.path.relpath(os.path.abspath(path), ROOT)
    cmd = [sys.executable, os.path.join(TOOLS, 'modules.py'), ROOT, '--one', p]
    if frag:
        cmd.append('--frag')
    out = subprocess.run(cmd, input=text, capture_output=True, text=True, check=True).stdout
    return out if frag else std_imports(out)

# The standard modules a file uses, each to be imported (lang main
# cdb27c3e: a standard module needs `import`).
STD = ['data', 'io', 'is', 'iter', 'math', 'os', 'string', 'to', 'vector']

def code(s):
    """`s` without its comments and with its strings and bytes blanked."""
    out = []
    i, n = 0, len(s)
    while i < n:
        c = s[i]
        if s.startswith(';;', i):
            j = s.find('\n', i)
            i = n if j < 0 else j
            continue
        if c in '"`':
            j = i + 1
            while j < n and s[j] != c:
                if s[j] == '\\':
                    j += 1
                j += 1
            out.append('""')
            i = j + 1
            continue
        if c == "'" and i + 2 < n and s[i + 2] == "'":
            out.append('0')
            i += 3
            continue
        out.append(c)
        i += 1
    return ''.join(out)

def std_imports(s):
    """`s` with the line `import a, b` of the standard modules it uses,
    after its heading comments."""
    body = code(s)
    used = [m for m in STD if re.search(r'(?<![\w.@])' + m + r'\.[a-z]', body)]
    L = s.split('\n')
    k = [i for i, l in enumerate(L) if re.match(r'^import [a-z, ]+$', l)]
    if k:
        if used:
            L[k[0]] = 'import ' + ', '.join(used)
        else:
            del L[k[0]]
    elif used:
        i = 0
        while i < len(L) and (L[i].startswith(';;') or L[i].strip() == ''):
            i += 1
        L.insert(i, 'import ' + ', '.join(used))
    return '\n'.join(L)
