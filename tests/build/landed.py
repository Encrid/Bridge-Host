# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import os
import sys
import time
from pathlib import Path

OLD = len('old\n')


def size(path):
    # A listing opens no file, so it never blocks the rename of a put on Windows.
    try:
        with os.scandir(path.parent) as entries:
            return next((entry.stat().st_size for entry in entries if entry.name == path.name), OLD)
    except OSError:
        return OLD


def main():
    first, others = Path(sys.argv[1]), [Path(name) for name in sys.argv[2:]]
    print('ready', flush=True)
    end = time.monotonic() + 60
    while size(first) == OLD and time.monotonic() < end:
        pass
    if size(first) == OLD:
        sys.exit('landed: the first file did not change in 60 seconds')
    new = [path.name for path in others if size(path) != OLD]
    print('the first file is new, and so are %d of %d other files' % (len(new), len(others)), flush=True)


if __name__ == '__main__':
    main()
