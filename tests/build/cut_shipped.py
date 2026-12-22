# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import sys
from pathlib import Path, PurePosixPath


MODES = ('real', 'old', 'link', 'renamed', 'unlinked')


def is_cut(artifact):
    """A cut build: a name with -cut, or a define of a cut, as NET_CUT_NEAR_ONLY."""
    return '-cut' in artifact['name'] or any('_CUT_' in word for word in artifact.get('defines', []))


def links_test(artifact, archives):
    """True when the artifact links an archive of the build that is a test artifact or a cut, by the name of the path."""
    linked = [archives.get(PurePosixPath(path).stem) for path in artifact.get('link', [])]
    return any(archive and (archive.get('test') or is_cut(archive)) for archive in linked)


def shipped_as(every, mode):
    """Gives the shipped artifacts. old drops test from the cut archives. link ships a program that links a cut archive;
    renamed ships one that links a test archive with a cut define and no -cut in its name; unlinked drops the link."""
    every = every + ([{'name': 'net-relay-near', 'kind': 'archive', 'test': True, 'defines': ['NET_CUT_NEAR_ONLY']}]
                     if mode == 'renamed' else [])
    shipped = [artifact for artifact in every if not artifact.get('test')
               or (mode == 'old' and is_cut(artifact) and artifact['kind'] == 'archive')]
    if mode in ('link', 'renamed', 'unlinked'):
        link = {'link': ['{out}/net-cut-near.a'], 'renamed': ['{out}/net-relay-near.a']}.get(mode, [])
        shipped.append({'name': 'net-replica-shipped', 'kind': 'program', 'link': link})
    return every, shipped


def main():
    root = Path(sys.argv[1])
    sys.path.insert(0, str(root / '.toolchain' / 'tools'))
    import build
    import shared
    every = build.artifacts(shared.config(root))
    for line in sys.stdin:
        if line.strip() in MODES:
            known, shipped = shipped_as(every, line.strip())
            archives = {artifact['name']: artifact for artifact in known if artifact['kind'] == 'archive'}
            cuts = sorted(artifact['name'] for artifact in shipped if is_cut(artifact) or links_test(artifact, archives))
            print('shipped cut builds: %d%s' % (len(cuts), ''.join(' ' + name for name in cuts)))
        else:
            print('cut_shipped.py: no mode %s: the modes are %s' % (line.strip(), ', '.join(MODES)))
        print('', flush=True)


main()
