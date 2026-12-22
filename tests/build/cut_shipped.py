# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import sys
from pathlib import Path


def is_cut(artifact):
    """A cut build: a name with -cut, a define of a cut, as NET_CUT_NEAR_ONLY, or a link of a cut archive."""
    return ('-cut' in artifact['name'] or any('_CUT_' in word for word in artifact.get('defines', []))
            or any('-cut' in word for word in artifact.get('link', [])))


def shipped_as(every, mode):
    """Gives the shipped artifacts. old drops test from the cut archives. link ships a cut program under a new name; unlinked also drops its link."""
    shipped = [artifact for artifact in every if not artifact.get('test')
               or (mode == 'old' and is_cut(artifact) and artifact['kind'] == 'archive')]
    if mode in ('link', 'unlinked'):
        program = dict(next(artifact for artifact in every if artifact['name'] == 'net-replica-cut-near'))
        program.update(name='net-replica-shipped', test=False)
        program['link'] = program['link'] if mode == 'link' else []
        shipped.append(program)
    return shipped


def main():
    root = Path(sys.argv[1])
    sys.path.insert(0, str(root / '.toolchain' / 'tools'))
    import build
    import shared
    every = build.artifacts(shared.config(root))
    for line in sys.stdin:
        shipped = shipped_as(every, line.strip())
        cuts = sorted(artifact['name'] for artifact in shipped if is_cut(artifact))
        print('shipped cut builds: %d%s' % (len(cuts), ''.join(' ' + name for name in cuts)))
        print('', flush=True)


main()
