# The Atmos that a converter of tools/ writes, in the form from before the
# modules, made a module of the port (tools/modules.py --one, with the map
# of the conversion, tools/modules-map.json).
import os, subprocess, sys

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)

def to_module(path, text, frag=False):
    """`text`, the old form of the file `path` (or of a part of it, with
    `frag`), as a module."""
    p = os.path.relpath(os.path.abspath(path), ROOT)
    cmd = [sys.executable, os.path.join(TOOLS, 'modules.py'), ROOT, '--one', p]
    if frag:
        cmd.append('--frag')
    return subprocess.run(cmd, input=text, capture_output=True, text=True, check=True).stdout
