# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import os
import shutil
import subprocess
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

# Writes the hook commit-msg with hooked of fetch.py into a new repository, and prints what git does with commits.
# It makes 1 repository, and each input gets a copy of it. 4 threads run the inputs, and an equal input runs 1 time.
SAID = ('the line is not', 'no fault in', 'not checked', 'is gone', 'may be kept', 'more than 1 line')
ENV = dict(os.environ, GIT_CONFIG_GLOBAL=os.devnull, GIT_CONFIG_NOSYSTEM='1')
HOOKED = 'import sys; sys.path.insert(0, sys.argv[1]); import fetch; from pathlib import Path; fetch.hooked(Path(sys.argv[2]))'
SAYS = threading.local()


def say(text):
    SAYS.lines.append(text)


def git(repo, *more, env=None):
    done = subprocess.run(['git', '-C', str(repo)] + list(more), capture_output=True, text=True, env=env or ENV)
    return done.returncode, [line.strip() for line in (done.stdout + done.stderr).splitlines() if line.strip()]


def committed(repo, place, good, count, more=(), env=None):
    (repo / ('%d.txt' % count)).write_text('change %d' % count, encoding='utf-8')
    git(repo, 'add', '-A')
    message = 'fix(test): make the change %d' % count if good else 'make the change %d' % count
    status, lines = git(repo, 'commit', '-q', *(['-m', message] if good is not None else []), *more, env=env)
    said = [line for line in lines if any(text in line for text in SAID)]
    say('%s: %s message: %s, and the hook said: %s' % (place, {True: 'a good', False: 'a bad', None: 'an edited'}[good],
                                                         'refused' if status else 'made',
                                                         ' | '.join(said) if said else 'nothing'))


def fetched(root, repo):
    done = subprocess.run([sys.executable, '-c', HOOKED, str(root / '.toolchain' / 'tools'), str(repo)],
                          capture_output=True, text=True, env=ENV)
    for line in (done.stdout + done.stderr).splitlines():
        if 'hook' in line or done.returncode:
            say(line)


def stamp(path):
    return (path.stat().st_mtime_ns, path.stat().st_ino) if path.is_file() else None


def made(root, repo):
    shutil.copytree(root / '.toolchain', repo / '.toolchain', ignore=shutil.ignore_patterns('tests', 'docs',
                                                                                             '__pycache__'))
    git(repo, 'init', '-q', '-b', 'main', str(repo))
    for key, value in (('user.name', 'hook'), ('user.email', 'hook@example.invalid'), ('core.autocrlf', 'false')):
        git(repo, 'config', key, value)
    git(repo, 'add', '-A')
    git(repo, 'commit', '-q', '--no-verify', '-m', 'feat(test): add the toolchain')


def written(path, text):
    # Its own process writes the hook. A process that another thread starts here can hold a file that this process
    # has open for writing, and Linux then refuses to run the hook: Text file busy.
    subprocess.run([sys.executable, '-I', '-c', 'import sys; open(sys.argv[1], "wb").write(sys.stdin.buffer.read())',
                    str(path)], input=text.encode('utf-8'), check=True)


def editor(case, lines):
    script = case / 'editor.py'
    script.write_text('import sys\nfrom pathlib import Path\npath = Path(sys.argv[1])\n'
                      'path.write_text(%r + path.read_text(encoding="utf-8"), encoding="utf-8")\n' % lines,
                      encoding='utf-8')
    return dict(ENV, GIT_EDITOR='"%s" "%s"' % (Path(sys.executable).as_posix(), script.as_posix()))


def special(root, case, repo, hook, mode):
    if mode in ('again', 'again-edited'):
        before = stamp(hook)
        if mode == 'again-edited':
            hook.write_text(hook.read_text(encoding='utf-8') + '# edited\n', encoding='utf-8', newline='\n')
        fetched(root, repo)
        say('the hook after a second fetch: %s' % ('unchanged' if stamp(hook) == before else 'written again'))
    elif mode in ('gone', 'gone-not'):
        text = hook.read_text(encoding='utf-8')
        start = text.index('python=') + len('python=')
        end = text.index('\n', start)
        if mode == 'gone':
            written(hook, text[:start] + "'%s'" % (case / 'nowhere' / 'python').as_posix() + text[end:])
        committed(repo, 'the checkout', True, 1)
    elif mode in ('note', 'note-not'):
        committed(repo, 'the checkout', True, 1, ['-m', '# a note'] if mode == 'note' else [])
    else:
        lines = 'fix(test): make the change 1\n' + ('and a second line\n' if mode == 'scissors-two' else '')
        committed(repo, 'the checkout', None, 1, ['-v'], env=editor(case, lines))


def answer(root, base, case, mode):
    repo, other = case / 'repo', case / 'other'
    shutil.copytree(base, repo)
    _, hooks = git(repo, 'rev-parse', '--path-format=absolute', '--git-path', 'hooks')
    hook = Path(hooks[0]) / 'commit-msg'
    if mode == 'foreign':
        hook.parent.mkdir(parents=True, exist_ok=True)
        hook.write_text('#!/bin/sh\nexit 0\n', encoding='utf-8', newline='\n')
    if mode in ('outside', 'inside'):
        folder = case / 'shared' if mode == 'outside' else repo / '.git' / 'kept_hooks'
        git(repo, 'config', 'core.hooksPath', str(folder))
        hook = folder / 'commit-msg'
    if mode != 'none':
        fetched(root, repo)
    say('the hook after fetch: %s' % ('there' if hook.is_file() else 'missing'))
    if mode in ('again', 'again-edited', 'gone', 'gone-not', 'note', 'note-not', 'scissors', 'scissors-two'):
        return special(root, case, repo, hook, mode)
    git(repo, 'worktree', 'add', '-q', '-b', 'side', str(other))
    if mode in ('fallback', 'fallback-not'):
        if mode == 'fallback':
            (other / '.toolchain' / 'tools' / 'commits.py').write_text('import sys\n', encoding='utf-8')
        return committed(other, 'a worktree', False, 1)
    for place, folder in (('the checkout', repo), ('a worktree', other)):
        committed(folder, place, False, 1)
        committed(folder, place, True, 2)
    return None


def told(root, base, case, mode):
    SAYS.lines = []
    answer(root, base, case / mode, mode)
    return '\n'.join(SAYS.lines)


def main():
    root, case = Path(sys.argv[1]), Path(sys.argv[2])
    lines = [line.strip() for line in sys.stdin]
    kinds = list(dict.fromkeys(lines))
    made(root, case / 'base')
    with ThreadPoolExecutor(4) as pool:
        said = dict(zip(kinds, pool.map(lambda mode: told(root, case / 'base', case, mode), kinds)))
    for number, line in enumerate(lines):
        print('row %d:' % (number + 1))
        print(said[line])
        print('row %d done' % (number + 1), flush=True)


if __name__ == '__main__':
    main()
