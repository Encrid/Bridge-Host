# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import re
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

# Runs text.py on a copy of the toolchain with 1 case file, and prints what it says.
END = chr(10)
CASE = ('[[case]]' + END + 'name = "twice"' + END + 'claims = { status = 0, line = ["a"]%s }' + END)


def laid(root, folder, cases):
    shutil.copytree(root / '.toolchain', folder / '.toolchain', ignore=shutil.ignore_patterns('tests', 'docs',
                                                                                              '__pycache__'))
    project = folder / '.toolchain' / 'project.toml'
    text = re.sub(r'(?m)^cases = .*' + END, '', project.read_text(encoding='utf-8'))
    text, count = re.subn(r'(?m)^\[test\]' + END, '[test]' + END + 'cases = "%s"' % cases + END, text, count=1)
    if count != 1:
        sys.exit('case_toml.py: the project.toml has no [test]')
    project.write_text(text, encoding='utf-8', newline=END)


def answer(root, folder, kind):
    laid(root, folder, {'outside': '../elsewhere', 'inside': 'tests/elsewhere'}.get(kind, 'tests/cases'))
    (folder / 'tests' / 'cases').mkdir(parents=True, exist_ok=True)
    more = ', line = ["b"]' if kind == 'twice' else ''
    (folder / 'tests' / 'cases' / 'twice.toml').write_text(CASE % more, encoding='utf-8', newline=END)
    done = subprocess.run([sys.executable, str(folder / '.toolchain' / 'tools' / 'text.py'), '--root', str(folder)],
                          capture_output=True, text=True, errors='replace')
    said = [one for one in (done.stdout + done.stderr).splitlines() if 'TOML' in one or 'outside' in one
            or one.startswith('no fault')]
    return 'text.py gives %d' % done.returncode + ''.join(END + one for one in said)


def main():
    root, case = Path(sys.argv[1]), Path(sys.argv[2])
    lines = [line.strip() for line in sys.stdin]
    kinds = list(dict.fromkeys(lines))
    with ThreadPoolExecutor(4) as pool:
        said = dict(zip(kinds, pool.map(lambda kind: answer(root, case / kind, kind), kinds)))
    for number, line in enumerate(lines):
        print('row %d:' % (number + 1))
        print(said[line])
        print('row %d done' % (number + 1), flush=True)


if __name__ == '__main__':
    main()
