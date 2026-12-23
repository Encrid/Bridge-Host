# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import os
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

OWN = {'good': 'fix(range): add a commit of the branch', 'bad': 'Add a commit of the branch'}
ENV = dict(os.environ, GIT_AUTHOR_NAME='case', GIT_AUTHOR_EMAIL='case@case', GIT_COMMITTER_NAME='case',
           GIT_COMMITTER_EMAIL='case@case', GIT_CONFIG_GLOBAL=os.devnull, GIT_CONFIG_NOSYSTEM='1')


def git(where, *words):
    done = subprocess.run(['git', '-C', str(where)] + list(words), capture_output=True, text=True, env=ENV)
    if done.returncode:
        sys.exit('git %s: %s' % (' '.join(words), done.stderr.strip()))


def laid(work):
    """Lay a checkout of a remote with dev and main, where main holds a merge whose line breaks the rule."""
    work.mkdir(parents=True)
    git(work, 'init', '-q', '-b', 'dev')
    git(work, 'commit', '-q', '--allow-empty', '-m', 'docs(range): start the history')
    git(work, 'branch', 'main')
    git(work, 'commit', '-q', '--allow-empty', '-m', 'feat(range): add a commit of dev')
    git(work, 'checkout', '-q', 'main')
    git(work, 'merge', '-q', '--no-ff', 'dev', '-m', 'Release v0.5.1: promote dev into main (#1)')
    git(work, 'update-ref', 'refs/remotes/origin/dev', 'dev')
    git(work, 'update-ref', 'refs/remotes/origin/main', 'main')


def answer(root, base, work, line):
    start, own = line.split()
    shutil.copytree(base, work)
    git(work, 'checkout', '-q', '-b', 'branch', 'origin/' + start)
    git(work, 'commit', '-q', '--allow-empty', '-m', OWN[own])
    git(work, 'branch', '-q', '-D', 'dev', 'main')
    done = subprocess.run([sys.executable, str(root / '.toolchain' / 'tools' / 'commits.py'), '--root', str(work)],
                          capture_output=True, text=True, env=ENV)
    return 'from %s, the check gives %d: %s' % (start, done.returncode, ' / '.join(done.stdout.strip().split('\n')))


def main():
    root, case = Path(sys.argv[1]), Path(sys.argv[2])
    lines = [line.strip() for line in sys.stdin]
    kinds = list(dict.fromkeys(lines))
    laid(case / 'base')
    with ThreadPoolExecutor(4) as pool:
        said = dict(zip(kinds, pool.map(lambda line: answer(root, case / 'base', case / line.replace(' ', '_'), line), kinds)))
    for number, line in enumerate(lines):
        print('row %d:' % (number + 1))
        print(said[line])
        print('row %d done' % (number + 1), flush=True)


if __name__ == '__main__':
    main()
