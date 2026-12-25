# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import argparse
import sys
from pathlib import Path


MODES = ('real', 'old', 'link', 'renamed', 'unlinked', 'stray', 'dist', 'outside')


def is_cut(artifact):
    """A cut build: a name with -cut, or a define of a cut, as NET_CUT_NEAR_ONLY."""
    return '-cut' in artifact['name'] or any('_CUT_' in word for word in artifact.get('defines', []))


def linked_of(artifact, named, values):
    """Gives the artifacts that the artifact links in the build output, and the first link there that names none. Each
    link is expanded and resolved, so any spelling of the out folder counts. A link outside it is not of this build."""
    import shared
    out, found, stray = Path(values['out']).resolve(), [], None
    for path in artifact.get('link', []):
        file = Path(shared.expanded([path], values)[0]).resolve()
        name = file.name.split('.')[0]
        if file.is_relative_to(out) and name in named:
            found.append(named[name])
        stray = stray or (file.name if file.is_relative_to(out) and name not in named else None)
    return found, stray


def shipped_as(every, mode):
    """Gives the shipped artifacts. old drops test from the cut archives. link ships a program that links a cut archive;
    renamed ships one that links a test archive with a cut define and no -cut in its name; stray ships one that links a
    file of no artifact; dist links net-cut-near by another spelling of the out folder, and outside links a file of that
    name outside it; unlinked drops the link."""
    every = every + ([{'name': 'net-relay-near', 'kind': 'archive', 'test': True, 'defines': ['NET_CUT_NEAR_ONLY']}]
                     if mode == 'renamed' else [])
    shipped = [artifact for artifact in every if not artifact.get('test')
               or (mode == 'old' and is_cut(artifact) and artifact['kind'] == 'archive')]
    if mode in ('link', 'renamed', 'unlinked', 'stray', 'dist', 'outside'):
        link = {'link': ['{out}/net-cut-near{library}'], 'renamed': ['{out}/net-relay-near.a'],
                'stray': ['{out}/net-gone.a'], 'dist': ['{dist}/scratch/net-cut-near.a'],
                'outside': ['{dist}/net-cut-near.a']}.get(mode, [])
        shipped.append({'name': 'net-replica-shipped', 'kind': 'program', 'link': link})
    return every, shipped


def judged(every, mode, values):
    """Writes the cut builds that a mode ships, or the first link under {out} that names no artifact."""
    known, shipped = shipped_as(every, mode)
    named = {artifact['name']: artifact for artifact in known}
    links = {artifact['name']: linked_of(artifact, named, values) for artifact in shipped}
    stray = [(name, link[1]) for name, link in links.items() if link[1]]
    if stray:
        print('cut_shipped.py: %s links the file %s of the build output, which names no artifact' % stray[0])
        return
    cuts = sorted(artifact['name'] for artifact in shipped if is_cut(artifact)
                  or any(a.get('test') or is_cut(a) for a in links[artifact['name']][0]))
    print('shipped cut builds: %d%s' % (len(cuts), ''.join(' ' + name for name in cuts)))


def main():
    root = Path(sys.argv[1])
    sys.path.insert(0, str(root / '.toolchain' / 'tools'))
    import build
    import fetch
    config, values = build.prepared(argparse.Namespace(root=root, target=sys.argv[2], debug=False, out=None, set=[],
                                                       part=None))
    fetch.sources(config, values, False)
    every = build.artifacts(config)
    for number, line in enumerate(sys.stdin):
        print('row %d:' % (number + 1), flush=True)
        if not line.strip():
            print('cut_shipped.py: an empty row names no mode')
        elif line.strip() in MODES:
            judged(every, line.strip(), values)
        else:
            print('cut_shipped.py: no mode %s: the modes are %s' % (line.strip(), ', '.join(MODES)))
        print('row %d done' % (number + 1), flush=True)


main()
