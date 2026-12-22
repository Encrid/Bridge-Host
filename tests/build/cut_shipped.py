# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import sys
from pathlib import Path


def is_cut(artifact):
    """A cut build: a name with -cut, or a define of a cut, as NET_CUT_NEAR_ONLY."""
    return '-cut' in artifact['name'] or any('_CUT_' in word for word in artifact.get('defines', []))


def main():
    root = Path(sys.argv[1])
    sys.path.insert(0, str(root / '.toolchain' / 'tools'))
    import build
    import shared
    every = build.artifacts(shared.config(root))
    for line in sys.stdin:
        old = line.split() == ['old']
        shipped = [artifact for artifact in every if not artifact.get('test')
                   or (old and is_cut(artifact) and artifact['kind'] == 'archive')]
        cuts = sorted(artifact['name'] for artifact in shipped if is_cut(artifact))
        print('shipped cut builds: %d%s' % (len(cuts), ''.join(' ' + name for name in cuts)))
        print('', flush=True)


main()
