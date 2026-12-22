# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import subprocess
import sys
import tempfile
from pathlib import Path

from shared import HERE, arguments, base, die, repository

TOOLS = ('layout', 'workflows', 'text', 'prose', 'pseudo', 'xref', 'dup', 'cover', 'licence', 'paths', 'commits', 'style', 'c23',
         'parts')
INTO = 'dev'


def scope(root):
    since = repository(root) and base(root, INTO)
    if not since:
        return True
    changed = subprocess.run(['git', '-C', str(root), 'diff', '--name-only', since], capture_output=True, text=True)
    if changed.returncode:
        die('git diff %s: %s' % (since, changed.stderr.strip()))
    with tempfile.TemporaryDirectory() as folder:
        listed = Path(folder) / 'changed.txt'
        listed.write_text(changed.stdout, encoding='utf-8')
        program = HERE / '.toolchain' / 'tools' / 'scope.py'
        done = subprocess.run([sys.executable, str(program), '--root', str(root), '--changed', str(listed),
                               '--into', INTO], stdout=subprocess.DEVNULL)
    return done.returncode == 0


def main():
    args = arguments('--commits')
    failed = []
    for tool in TOOLS:
        print(tool + '.py', flush=True)
        more = ['--commits', args.commits] if tool == 'commits' and args.commits else []
        program = HERE / '.toolchain' / 'tools' / (tool + '.py')
        done = subprocess.run([sys.executable, str(program), '--root', str(args.root)] + more)
        if done.returncode:
            failed.append(tool)
    print('scope.py', flush=True)
    if not scope(args.root):
        failed.append('scope')
    if failed:
        die('failed: ' + ' '.join(failed))
    print('every check passes')


if __name__ == '__main__':
    main()
