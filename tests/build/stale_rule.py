# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import random
import sys
from pathlib import Path

# The rule of the outputs that no artifact makes. For each seed it draws a build folder for the artifacts of this
# project: the outputs of some artifacts, of their variants and of a drawn beside file, files with the name of an
# output of a removed artifact in the folders of the outputs, and other files: files with no such name, and outputs in
# a folder of objects. It writes the list of the run before: the outputs that it drew, an old program of no extension
# and a file outside the folder. It also draws a part, as a run of --part names it, and in half of the seeds a scope, as the run fail
# gives it. Then stale_removed of test.py runs.
# The rule finds the outputs and their patterns on its own: it reads the configuration with shared.config, walks the
# artifacts, the list of modules with its defaults, the variants and the beside files of each, and takes the path of
# each from output_of of build.py.
# The claim: stale_removed removes each output of a removed artifact, each listed old file in the folder, and with a
# scope each output of an artifact out of the scope. It keeps each output of an artifact, of each part, each other
# file and the file outside the folder. A case that names the output of a removed artifact then finds no file.
# Each line of the input names a mode. kept runs test.py as it is. none finds no pattern of an output, so it
# removes nothing. made finds no output of an artifact, so it removes them too. top looks only in the top folder of
# the outputs. variants finds no variant of an artifact. part takes the configuration of the drawn part only.
# beside finds no beside file. listed reads no list of the run before. scope drops the scope.


def outputs(build, config, values):
    defaults, made, variants, patterns = config.get('module', {}), {}, set(), set()
    for row in [dict(defaults, **module) for module in config.get('modules', [])] + config.get('artifact', []):
        for one in [row] + [dict(row, **variant) for variant in row.get('variants', [])]:
            path = build.output_of(config, values, one)[1]
            made[path] = one
            for file in one.get('beside', []):
                made[path.parent / Path(file).name] = one
            if one is not row:
                variants.add(path)
            pattern = build.output_of(config, values, dict(one, name='*'))[1]
            if pattern.name != '*':
                patterns.add(pattern)
    return made, variants, patterns


def drawn(draw, build, config, values, scope):
    out = Path(values['out'])
    made, variants, patterns = outputs(build, config, values)
    wanted = outputs(build, scope, values)[0] if scope else made
    every = sorted(made)
    kept = draw.sample(every, min(len(every), draw.randint(4, 12)))
    kept = set(kept + draw.sample(sorted(variants), min(len(variants), draw.randint(1, 3))))
    kept |= {path for path, row in made.items() if row.get('beside') and path.name in row['beside']}
    gone = sorted(path for path in kept if path not in wanted)
    kept = sorted(path for path in kept if path in wanted)
    stale = [pattern.parent / pattern.name.replace('*', 'removed-%d' % draw.randrange(1000))
             for pattern in draw.sample(sorted(patterns), min(len(patterns), draw.randint(2, 6)))]
    listed = [out / ('oldprog%d' % draw.randrange(1000))]
    outside = [out.parent / 'outside.bin']
    others = [out / 'notes.txt', out / 'left', out / 'obj' / 'old.exe', out / 'obj' / 'old.dll'] + outside
    for path in kept + gone + stale + listed + others:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(b'x')
    (out / 'outputs.txt').write_text(''.join('%s\n' % path for path in kept + gone + listed + outside), encoding='utf-8')
    return made, variants, kept, stale + gone + listed, others


def beside_of(draw, config):
    # A drawn artifact gets a beside file, as a library that a program needs.
    rows = [one for one in config.get('artifact', []) if not one.get('variants')]
    picked = draw.choice(rows)
    name = 'beside%d.dll' % draw.randrange(1000)
    return dict(config, artifact=[dict(one, beside=[name]) if one is picked else one for one in config['artifact']])


def checked(test, build, base, values, seed, work, mode, counts):
    draw = random.Random(seed)
    values = dict(values, out=(work / str(seed) / 'out').as_posix())
    config = beside_of(draw, base)
    rows = config.get('artifact', [])
    scope = dict(config, artifact=draw.sample(rows, len(rows) // 2), modules=[]) if draw.random() < 0.5 else None
    made, variants, kept, stale, others = drawn(draw, build, config, values, scope)
    parts = sorted(config.get('parts', {}))
    part = draw.choice(parts) if parts else None
    test.whole_of = lambda values: config
    if mode == 'part' and part:
        test.whole_of = lambda values: build.kept(config, build.needed(config, [part]))
    if mode == 'beside':
        test.whole_of = lambda values: dict(config, artifact=[{key: value for key, value in one.items() if key != 'beside'}
                                                              for one in config['artifact']])
    test.stale_removed(values, scope)
    failed = []
    for path in stale:
        if path.exists():
            failed.append('seed %d: %s is the output of no artifact%s, and it is still there' % (
                seed, path.name, ' of the scope' if scope else ''))
    for path in kept + others:
        if not path.exists():
            failed.append('seed %d: %s is gone, and %s' % (seed, path.name, 'an artifact makes it' if path in made
                                                         else 'it is no output'))
    counts['cases'] += not stale[0].is_file()
    counts['removed'] += sum(1 for path in stale if not path.exists())
    counts['kept'] += sum(1 for path in kept if path.exists())
    counts['variants'] += sum(1 for path in kept if path in variants and path.exists())
    counts['parts'] += sum(1 for path in kept if path.exists() and part and made[path].get('part') != part)
    counts['besides'] += sum(1 for path in kept if path.exists() and path.name in made[path].get('beside', []))
    counts['listed'] += sum(1 for path in stale if path.name.startswith('oldprog') and not path.exists())
    counts['scoped'] += bool(scope)
    counts['others'] += sum(1 for path in others if path.exists())
    counts['folders'] += sum(1 for path in stale if path.parent != Path(values['out']))
    return failed


def cut(test, mode, plain):
    every, removed = plain[0], plain[2]
    if mode == 'none':
        test.outputs_of = lambda config, values: (every(config, values)[0], set())
    if mode == 'made':
        test.outputs_of = lambda config, values: (set(), every(config, values)[1])
    if mode == 'top':
        test.outputs_of = lambda config, values: (every(config, values)[0], {
            one for one in every(config, values)[1] if one.parent == Path(values['out'])})
    if mode == 'variants':
        test.outputs_of = lambda config, values: every(dict(config, artifact=[dict(one, variants=[]) for one in config.get(
            'artifact', [])], modules=[dict(one, variants=[]) for one in config.get('modules', [])]), values)
    if mode == 'listed':
        test.OUTPUTS = 'none.txt'
    if mode == 'scope':
        test.stale_removed = lambda values, scope=None: removed(values)


def main():
    root, work = Path(sys.argv[1]), Path(sys.argv[3])
    # The seeds are a file of 1 seed on each line, as {seeds} gives, or a list with commas.
    given = Path(sys.argv[2])
    seeds = [int(one) for one in (given.read_text(encoding='utf-8').split() if given.is_file() else sys.argv[2].split(','))]
    sys.path.insert(0, str(root / '.toolchain' / 'tools'))
    import build
    import shared
    import test
    sys.argv = ['test.py', '--root', str(root)]
    _, values = build.ready(shared.arguments('-k'), True)
    config = shared.config(root)
    plain = (test.outputs_of, test.whole_of, test.stale_removed, test.OUTPUTS)
    whole = test.whole_of(values) == config
    for number, line in enumerate(sys.stdin):
        mode = line.strip()
        print('row %d:' % (number + 1), flush=True)
        test.outputs_of, test.whole_of, test.stale_removed, test.OUTPUTS = plain
        cut(test, mode, plain)
        counts = dict.fromkeys(('removed', 'kept', 'variants', 'parts', 'besides', 'listed', 'scoped', 'others',
                                'folders', 'cases'), 0)
        failed, failing = [], 0
        for seed in seeds:
            more = checked(test, build, config, values, seed, work / mode, mode, counts)
            failed, failing = failed + more, failing + bool(more)
        for one in failed[:3]:
            print(one)
        print('the stale rule, %s: %d seeds, %d fail in %d seeds, reach: %d removed, %d in the folder of an artifact, %d listed '
              'removed, %d seeds with a scope, %d outputs kept, %d of variants, %d of other parts, %d beside, %d other files kept' % (
                  mode, len(seeds), len(failed), failing, counts['removed'], counts['folders'], counts['listed'], counts['scoped'],
                  counts['kept'], counts['variants'], counts['parts'], counts['besides'], counts['others']))
        print('the stale rule, %s: whole_of gives the configuration of the project: %s' % (mode, 'yes' if whole else 'no'))
        print('the stale rule, %s: a case that names a removed artifact finds no file in each seed: %s'
              % (mode, 'yes' if counts['cases'] == len(seeds) else 'no'))
        print('the stale rule, %s: fails in at least 1 seed: %s' % (mode, 'yes' if failed else 'no'))
        print('row %d done' % (number + 1))
        print('', flush=True)


if __name__ == '__main__':
    main()
