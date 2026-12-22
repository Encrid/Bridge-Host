# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import subprocess
import sys
from pathlib import Path

SOURCE = '''#include "said.h"

#ifdef FLAGGED
#define SHOWN "said flagged"
#else
#define SHOWN SAID
#endif

#ifdef MANIFEST
[[gnu::section(MANIFEST_SECTION), gnu::used, gnu::retain]]
static const char WHO[] = MANIFEST;
#endif

#ifdef __wasm__
[[clang::export_name("said")]]
#else
[[gnu::visibility("default")]]
#endif
const char *said(void)
{
    return (SHOWN);
}
'''
ARTIFACT = '''[[artifact]]
name = "said"
kind = "%s"
sources = ["said.c"]
include = ["."]
manifest = ["test:said@1.0.0", "{own}"]
flags = [%s]
%s
'''
LINKS = {'wasm_module': 'link = ["{bb_wasm}/acc.wasm"]'}
OWN = ['kinds.toml', 'targets.toml', 'variables.toml', 'wasm_kinds.toml', 'wasm_targets.toml', 'wasm_sources.toml']


def laid(root, case, target, kind, flags):
    config = case / '.toolchain' / 'config'
    config.mkdir(parents=True, exist_ok=True)
    for name in OWN:
        text = (root / '.toolchain' / 'config' / name).read_text(encoding='utf-8')
        text = text.replace('into = "build/', 'into = "%s/build/' % root.as_posix())
        (config / name).write_text(text, encoding='utf-8')
    (case / '.toolchain' / 'project.toml').write_text('[project]\nname = "said"\ntargets = ["%s"]\n' % target)
    (config / 'artifacts.toml').write_text(ARTIFACT % (kind, ', '.join('"%s"' % flag for flag in flags), LINKS.get(kind, '')))
    (case / 'said.c').write_text(SOURCE)


def built(root, case, target, said):
    (case / 'said.h').write_text('#define SAID "%s"\n' % said)
    done = subprocess.run([sys.executable, str(root / '.toolchain' / 'tools' / 'build.py'), '--root', str(case),
                           '--target', target, '--set', 'jobs=1'], capture_output=True, text=True)
    if done.returncode:
        sys.exit('the build of %s ended with %d:\n%s%s' % (said, done.returncode, done.stdout, done.stderr))
    made = [path for path in (case / 'build').rglob('said.*') if path.suffix in ('.dll', '.so', '.dylib', '.wasm')]
    bytes = made[0].read_bytes()
    shown = [word for word in ('flagged', 'one', 'two') if b'said ' + word.encode() in bytes]
    print('built after %s: %s' % (said, (shown + ['none'])[0]))


def row(root, case, target, words):
    kind, flags = words[0], [word for word in words[1:] if word.startswith('-')]
    second = ' '.join(word for word in words[1:] if not word.startswith('-'))
    folder = case / kind
    laid(root, folder, target, kind, flags)
    built(root, folder, target, 'said one')
    built(root, folder, target, second)


def main():
    root, case, target = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3]
    for number, line in enumerate(sys.stdin):
        print('row %d:' % (number + 1), flush=True)
        row(root, case, target, line.split())
        print('status 0')
        print('row %d done' % (number + 1), flush=True)


if __name__ == '__main__':
    main()
