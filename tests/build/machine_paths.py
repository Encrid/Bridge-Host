# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import contextlib
import io
import os
import shutil
import subprocess
import sys
from pathlib import Path

# All rows run paths.py in this process, over 1 repository: each row removes the files of the row before it.
END = chr(10)
COLON = chr(92) + 'u003A'


def laid(folder, line):
    for old in folder.iterdir():
        if old.name != '.git':
            shutil.rmtree(old)
    name, text, body = (part.strip() for part in line.split(' | ', 2))
    (folder / name).parent.mkdir(parents=True)
    (folder / name).write_text(text.replace(' ~~ ', END) + END, encoding='utf-8', newline=END)
    if body:
        (folder / '.toolchain' / 'config').mkdir(parents=True)
        exception = '[[paths.exception]]' + END + END.join(one.strip() for one in body.split(';')) + END
        (folder / '.toolchain' / 'config' / 'checks.toml').write_text(exception.replace(':', COLON),
                                                                      encoding='utf-8', newline=END)


def checked(paths):
    said, code = io.StringIO(), 0
    with contextlib.redirect_stdout(said):
        try:
            paths.main()
        except SystemExit as ended:
            code = ended.code if isinstance(ended.code, int) else 1
            print('' if isinstance(ended.code, int) else ended.code)
    return code, said.getvalue().strip()


def main():
    root, folder = Path(sys.argv[1]), Path(sys.argv[2]) / 'project'
    os.environ.update(GIT_CONFIG_GLOBAL=os.devnull, GIT_CONFIG_NOSYSTEM='1')
    done = subprocess.run(['git', 'init', '-q', str(folder)], capture_output=True, text=True)
    if done.returncode:
        sys.exit('git init: %s' % done.stderr.strip())
    tools = root / '.toolchain' / 'tools'
    sys.path.insert(0, str(tools))
    import paths
    sys.argv = [str(tools / 'paths.py'), '--root', str(folder)]
    for number, line in enumerate(sys.stdin, 1):
        laid(folder, line.rstrip(END))
        code, said = checked(paths)
        print('row %d:\nthe check gives %d\n%s\nrow %d done' % (number, code, said, number), flush=True)


if __name__ == '__main__':
    main()
