# Copyright (C) 2026 Enkrid
#
# Under the GNU Affero General Public License, version 3 only: see license.
import subprocess
import sys
from pathlib import Path

SOURCE = '''#include "said.h"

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
    return (SAID);
}
'''
ARTIFACT = '''[[artifact]]
name = "said"
kind = "%s"
sources = ["said.c"]
include = ["."]
manifest = ["test:said@1.0.0", "{own}"]
%s
'''
LINKS = {'wasm_module': 'link = ["{bb_wasm}/acc.wasm"]'}
OWN = ['kinds.toml', 'targets.toml', 'variables.toml', 'wasm_kinds.toml', 'wasm_targets.toml', 'wasm_sources.toml']


def laid(root, case, target, kind):
    config = case / '.toolchain' / 'config'
    config.mkdir(parents=True, exist_ok=True)
    for name in OWN:
        text = (root / '.toolchain' / 'config' / name).read_text(encoding='utf-8')
        text = text.replace('into = "build/', 'into = "%s/build/' % root.as_posix())
        (config / name).write_text(text, encoding='utf-8')
    (case / '.toolchain' / 'project.toml').write_text('[project]\nname = "said"\ntargets = ["%s"]\n' % target)
    (config / 'artifacts.toml').write_text(ARTIFACT % (kind, LINKS.get(kind, '')))
    (case / 'said.c').write_text(SOURCE)


def built(root, case, target, said):
    (case / 'said.h').write_text('#define SAID "%s"\n' % said)
    done = subprocess.run([sys.executable, str(root / '.toolchain' / 'tools' / 'build.py'), '--root', str(case),
                           '--target', target], capture_output=True, text=True)
    if done.returncode:
        sys.exit('the build of %s failed:\n%s%s' % (said, done.stdout, done.stderr))
    made = [path for path in (case / 'build').rglob('said.*') if path.suffix in ('.dll', '.so', '.dylib', '.wasm')]
    bytes = made[0].read_bytes()
    print('built after %s: %s' % (said, 'one' if b'said one' in bytes else 'two' if b'said two' in bytes else 'none'))


def row(root, case, target, words):
    kind, second = words[0], ' '.join(words[1:])
    folder = case / kind
    laid(root, folder, target, kind)
    built(root, folder, target, 'said one')
    built(root, folder, target, second)


def main():
    root, case, target = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3]
    for line in sys.stdin:
        row(root, case, target, line.split())
        print('status 0\n', flush=True)


if __name__ == '__main__':
    main()
