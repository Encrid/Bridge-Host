# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import sys
from pathlib import Path

# Runs the step remove of a script on a stand-in program, and prints what test.py did to the program.


class Program:
    def __init__(self, calls):
        self.calls = calls

    def kill(self):
        self.calls.append('kill')

    def wait(self, timeout=None):
        self.calls.append('wait')


class Watch:
    def __init__(self, calls):
        self.calls = calls

    def cancel(self):
        self.calls.append('cancel')


def answer(test, home, line):
    home.mkdir(parents=True, exist_ok=True)
    (home / 'here.txt').write_text('here', encoding='utf-8')
    calls = []
    running = {'proc': Program(calls), 'watch': Watch(calls)}
    target = 'here.txt' if line.strip() == 'present' else 'gone.txt'
    try:
        test.scripted(running, [{'remove': [target]}], {}, {'root': str(home), 'case': str(home / 'case')})
        stop = 'no stop'
    except SystemExit as stopped:
        stop = 'stopped: %s' % stopped
    return '%s\nthe program: %s' % (stop, ' '.join(calls) or 'untouched')


def main():
    root, case = Path(sys.argv[1]), Path(sys.argv[2])
    sys.path.insert(0, str(root / '.toolchain' / 'tools'))
    import test
    for number, line in enumerate(sys.stdin):
        print('row %d:' % (number + 1), flush=True)
        print(answer(test, case / str(number), line), flush=True)
        print('row %d done' % (number + 1), flush=True)


if __name__ == '__main__':
    main()
