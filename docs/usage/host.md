# Bridge-Host

`bridge-host` is the reference host of Bridge: a program that runs a deployment of modules.

## Background

`bridge-host` runs the modules of a deployment file. It reads the file and its `.d/local.toml` overlay.
Then it reads the manifest of each module, loads the modules that a backend holds, and runs the phases in rounds.
It links the library of Bridge, and opens each backend that the deployment names, for example `bridge_native` of BB-Native or `bridge_wasm` of BB-Wasm.

## Install

Each release of the part `host` holds `Bridge-Host.zip`, with a folder for each target that holds `bridge-host`.
Download it, and compare its digest with `sha256.txt` of the release. Then run the program of the folder of the target of your machine.

## Usage

Run `bridge-host <config.toml>`, or `bridge-host --show-config <config.toml>` to print the deployment without running it.
`--show-config` prints each key and its whole value, with the file and the line that state it.
The host gives each line to the output in one piece, when the line is complete.
The host exits with 0 after a run, and with 2 after it prints its usage.
It exits with 1 if it refuses a key, if Bridge refuses a call, if a record is a failure, or at a second signal.

## The deployment file

A deployment is a TOML file. The document of the header `bridge.h` of Bridge tells what each value means to Bridge.

### The files

| File | Role |
| --- | --- |
| The file that the command names | The deployment. |
| A file of `presets` | A file that gives keys to the file that names it. A preset can name presets too. |
| `<file>.d/local.toml` | The local file. It is over each other file. |
| `<file>.d/lock` | The host holds it during a run, so only one run of a deployment goes on at a time. |
| `<file>.d/copies` | The folder of the copies of the native modules: *The content and the backends*. |

- A path counts from the folder of the file that states it: a preset, a path of `[content]`, the `library` of a backend, and `{ path = "..." }`.
- The host uses as it is a path that starts with `/` or `\`, or whose second character is `:`.
- A path is UTF-8 on each system, so it can have each letter.
- On Windows, the path of a preset and of a file of `[content]` can be past 260 characters. The path of `<file>.d/lock`, of a `library` and of a copy of a module can have at most 259.
- A file is over the files that it names. If two presets of one file give different values for a key, the host refuses the key.
- The paths of `[content]` and the pairs of `[order]` of all the files add up.
- For `read` and `write`, the first file that states the list gives the whole list. If a file states no list, the lists of the presets that it names add up.
- The host refuses a file that names itself, and reads a file that two files name only one time.
- The deployment and its presets are at most 256 files. A file that several presets name counts 1 time, and the local file does not count.
- The lists and the inline tables of a value nest at most 32 levels.
- It refuses a key that a file states twice, a key that it does not know, and an empty table.
- For a key that it needs and that no file states, it writes `not stated: <key>`.
- Only a local file that is not there counts as absent. If it is there and does not open, the host writes `cannot read '<file>.d/local.toml'`, and refuses the deployment. A link to nothing counts as absent.
- The local file cannot state `presets`, the keys of the world, `[budget]`, `[ranges]`, `[backend]` or `[checks]`.

### The world

| Key | Value |
| --- | --- |
| `presets` | A list of files. |
| `phases` | The names of the phases. A round runs them in this order. |
| `again` | The phases that a round can run again, each with its cap: `{ <phase> = <cap> }`, or `{}` for no phase. |
| `threads` | How many threads run a phase, from 1. |
| `stack` | The bytes of the stack of each thread of the world. |
| `observer_passes` | The most barriers that one call of Bridge runs in a row. |
| `table_growth` | The room that a table of storage asks for when it grows, in percent of its room. |
| `table_hash_fill` | The most fill of the hash of the tables of storage, in percent. |
| `table_retry` | The rows that a table of storage asks for again, in percent of its last ask. |
| `table_keep` | How many barriers in a row a table of storage stays with no row before storage frees it. At 1, the barrier that empties it frees it. |
| `failure_gap` | The least milliseconds between two records of one failure, from 1 to 2147483647. `"none"`: Bridge writes a record for each failure. The presets of the tests give 1000. |
| `track_changes` | `true`: Bridge keeps a number for each column, for the terms of `BRIDGE_CHANGED` and for `world.watch` of the inspector. `false`: it keeps none, and refuses those terms and `world.watch`. |
| `rounds` | The most rounds of the run, from 0 to 4294967295. 0 is no limit. |
| `live` | `false`: a quiet round ends the run. `true`: a quiet round does not end it. |

Each key but `presets` is needed.
`stack`, `observer_passes`, `table_growth`, `table_hash_fill`, `table_retry` and `table_keep` take a whole number from 1.
`failure_gap` is an `int32_t` of Bridge, so the host refuses 0 and each value past 2147483647. The word `none` gives `BRIDGE_NONE`.
Each key of `again` is a name of `phases`, and its cap is a whole number from 1 to 4294967295.
Bridge refuses a value outside the range that it allows.

`[budget]` holds the 13 limits of the world, and each one is needed.
`entities`, `tables`, `types`, `systems`, `terms`, `modules`, `persistent` and `columns` take a whole number from 1.
`sparse_sets`, `direct_indexed`, `references`, `heap` and `messages` take a whole number from 1, or `"none"`.
`heap` holds the items of the lists and the bytes of the strings of the components. A world whose types hold a string needs a number.
`messages` holds the messages that one call of the host applies, so a world whose types include a message needs a number.

`[ranges]` keeps ranges of entity ids, which the spawns of the modules leave alone. It is optional.
Each key is `host`, or the identity of a module with no version, such as `"game:net"`.
Its value is `{ first = <id>, count = <ids> }`, and both take a whole number from 1.
The spawns of that module fill from its range, and a range of `host` is for the host alone.

The host gives the ranges to Bridge in the order of `first`, so the place of a range does not hang on the files.
If two presets give one module two values of `first` or `count`, the host refuses the key.
Bridge refuses two ranges that share an id: `[ranges] ranges <index> and <index> share the id <index>`.

The table `[checks]` holds three switches. Each one is `true` or `false`, and each one is needed.

| Key | Value |
| --- | --- |
| `profile` | `true`: Bridge times each system and observer. |
| `validate` | `true`: Bridge checks each column for a write that no running system declared. |
| `usage` | `true`: at the end of the run, the host writes what the world used of its budget. |

If two files state different values for a check, the host refuses it, as it refuses each other key.
The document of the header `bridge.h` of Bridge tells what `profile` and `validate` do.

The table `[records]` tells what the host does with each record of Bridge.

| Key | Value |
| --- | --- |
| `written` | The highest level of a record that the host writes, from 0 to 7. |
| `failing` | The highest level of a record that is a failure, from 0 to 7. |

Each one is needed. A lower level is worse, and Bridge gives the level 3 to an error.

The table `[inspector]` sets the inspector of the world, which tools reach over HTTP. Each key but `identity` is needed.

| Key | Value |
| --- | --- |
| `socket` | `true`: the host serves the inspector on a socket of TCP. `false`: it opens no socket. |
| `address` | The IPv4 address of the socket, such as `"127.0.0.1"`. |
| `remote` | `true`: the address can be off the loopback, so other machines reach the world. `false`: the host refuses such an address. A tool must name the host by its IPv4 address or `localhost`: another name gives the status 403, and so does a web page. |
| `port` | The port of the socket, from 0 to 65535. At 0 the system gives a free port. |
| `connections` | The most connections that the host holds at once. Others wait in the queue of the system. |
| `requests` | The most requests that the host answers between 2 phases. |
| `write` | The most bytes that the host writes to one connection between 2 phases. A long answer goes out over several phases. |
| `identity` | The module, with its version, that each change of the inspector comes from, such as `"game:main@1.0.0"`. Unset, the inspector is read only. |
| `tokens`, `rows`, `page`, `bytes`, `room`, `describe` | The settings of the inspector, as `docs/extern/inspector/bridge_host_inspector.h.md` tells them. |

Each count takes a whole number from 1. The preset `world.toml` turns the socket off, on `127.0.0.1`.
With the socket on, the host writes `inspector: listening on <a>.<b>.<c>.<d>:<port>, <identity>`. `<identity>` is `read only`, or `as` and the identity.
It answers the requests that came after each phase. A refused socket, or a setting that the inspector refuses, ends the run with `inspector: <reason>`.

`[order] before` is a list of pairs of systems, each with its full name `<namespace>:<name>:<system>`.
In one phase, the first system of a pair runs before the second.
Two systems of two modules that conflict in one phase need a pair, or Bridge refuses the second module.

`[order] unload_before` is a list of pairs of modules, each with its name `<namespace>:<name>`, with no version.
At the end of a run, the first module of a pair unloads before the second.
Thus a module that holds objects that it made from the handles of another module stops before that module.

A pair holds for each version of its modules. A pair whose module is not loaded at the end has no effect.
The host refuses a name with no `:` or with `@`, and a pair that names one module twice. It also refuses a cycle of the pairs of all the files.
Bridge states no order between modules, so a deployment with no pair unloads its modules by identity.

### The content and the backends

| Key | Value |
| --- | --- |
| `[backend.<name>] library` | The library of a backend, with no suffix. The host adds `.dll`, `.so` or `.dylib`. |
| `[backend.<name>] <key>` | A setting of the backend: a text, a whole or real number, `true` or `false`. |
| `[content] paths` | The files and the folders of the modules. Each one is needed. |
| `[content] ignore` | The paths that the host does not read, with each path below them. |
| `[content] files` | The most files that the host looks at, from 1. |
| `[content] depth` | How many levels of folders the host reads in a folder of `paths`, from 1. |
| `[content] settle` | The milliseconds that the changes of the loaded modules wait for a later change, from 0. 0 is the default. |
| `[content] gone` | The milliseconds that a file must be absent before its module unloads, from 0. 250 is the default. |
| `[content.load] <identity>` or `all` | `true` loads the module, `false` does not. The key of an identity is over `all`. |
| `[content.start] <backend>` | `"ask"`, `"load"` or `"leave"`: what the host does with a module that the first look finds. |
| `[content.arrive] <backend>` | `"ask"`, `"load"` or `"leave"`: what the host does with a module that comes after the first look. |

The host needs each key of this table, but `[content] ignore`, `[content] settle`, `[content] gone`, a key of an identity in `[content.load]`, and the settings of a backend.
The host gives the settings of a backend to Bridge, which starts the backend with them.
The backend refuses a setting that is missing or that it does not know, so the deployment states each one.
The readme of a backend gives its settings.

To the backend `native`, the host also gives the setting `copies`: the folder `<file>.d/copies` of the deployment.
BB-Native loads each native module from a copy in that folder.
So a program can write the file of a loaded module, and a reload gives the new build.

Only 1 host runs on 1 deployment at a time, by the lock `<file>.d/lock`. Thus the folder belongs to 1 backend at a time, as BB-Native needs.
The host gives the backend `native` the bytes of the file that it read, and its path. So the copy holds the bytes whose manifest the host read.
A deployment that states `copies` under `[backend.native]` gives the setting 2 times, and BB-Native refuses to start.

A module asks for the backend `native` or `wasm` by the format of its file.
Each backend needs its keys of `[content.start]` and `[content.arrive]`.
With `"ask"`, the host writes `? load <identity>, <backend>, <file>`, and reads one whole line.
It loads the module only if the line is `yes`.

At a depth of 1, the host reads only the files of a folder of `paths`. At 2, it also reads the files of each folder in it.
It opens each folder by its path, and reads each file by its name in that folder. Thus a file of the content can be at each depth.
A native module loads from its copy in `<file>.d/copies`, and the loader of the system keeps its limit of length on that path.
mosl gives that limit in the document of its header `os.h`.

For a file that the system does not open, the host writes `cannot read '<file>'` one time. The file keeps its place in the room.
An empty file is a file too: `not a module: <file>: neither a wasm module nor a library`.

In each folder, the host looks at the entries in the order of the bytes of their names, on each system.
Thus the lines of a look, the files that get room, the reloads and the unloads come in the same order on each system.

It looks at `[content] files` files at most, and it does not read a file for which it has no room.
Each time its room becomes full, it writes `too many files: <count> are looked at`.
Each time a full room has room again, it writes `room again: each file is looked at`.

At each round, it loads a new module and unloads the module of a removed file.

A program that replaces a file can make it absent for a moment. So the module stays loaded until its file was absent for `[content] gone` milliseconds.
When a look does not find the file, the host writes `missing: <file>: <identity>, for content.gone`, 1 time for each absence.
A file that comes back in that time keeps its module, and changed bytes replace it. This is also true for a path of `paths` that names one file.

A path of `paths` that is absent at the first look refuses the run. After it, a path that goes for good unloads its modules, and the run goes on.

A path of `paths` can be there and not open. Its modules then stay, with no limit of time. The host writes `cannot read '<path>'` 1 time, and tries again at each round.
The same is true for a folder in it that holds a loaded module. With no loaded module there, the host writes nothing, and reads the folder at the next change in the path.

While such a folder does not open, a second folder of the path gives no line. The host also does not repeat a refused unload of the path.

If Bridge refuses the unload of a module, for example in a stopped world, the module stays loaded. The host asks again after a later load, reload or unload worked.
It replaces the module of a changed file only if the manifest states `reloadable=true` and the deployment states `hot_reload = true`.
Else it keeps the old module, and writes why. It also keeps it when the new file holds a module of another name.

The host reloads the changed modules of a look as one list, all of them or none.
So 2 modules that declare one type can change it together. A refused list keeps each old module running.
A list of more than one module needs backends that reload side by side, as BB-Wasm and BB-Native do.

The system can tell 2 files that a program wrote together in 2 rounds, for example on macOS.
Thus a build that writes more than one module sets `[content] settle`.
The changes then wait until that many milliseconds pass with no new change, and reload as one list. A held change goes when its file gets other bytes. The wait also starts again when a changed file replaces nothing. Each held change writes `held: <file>: <identity>, for content.settle`.

At its first look, the host reads every file of each path.
After it, the system tells the host which entries of each folder of `paths` changed, and the host reads only those files.
A change shows in the round after the system tells it. On macOS, the system tells it a few milliseconds after the change.
If the system loses changes, or names an entry that does not read as a file, the host reads that whole folder again.
Thus a removed file, a folder that comes in, and a file that another program holds are all found.

For a file of `paths`, the system watches the folder that holds the file. A change that names the file makes the host read it again.
A change of another entry of that folder reads nothing, for example the folder `<file>.d` beside the deployment.

The host never reads its own folder `<file>.d` as content, in a walk or in a watch. It holds the local file, the lock and the native copies.
The host reads no path that `[content] ignore` holds. Each time a look or `--show-config` skips such a path, the host writes `ignored: <path>`.
This line is a debug record, of the level 7. The host writes it and counts it as a record of that level: `[records]`.

For a path that the system does not watch, the host writes `cannot watch '<path>': read at each round`, one time for each time that the path comes.
Then it reads that path at each round.
A file that did not read is read again at each round, until it reads.
On Linux, the system does not tell the changes that another machine makes on a network file system. On macOS, it can miss them.

### The modules

Three kinds of table hold the keys of a module:

- `[module."<namespace>:<name>@<version>"]` holds them for one module.
- `[module.<backend>]` holds them for each module of a backend.
- `[module.all]` holds them for each module.

In one file, the table of the identity is over the table of the backend, and that one is over `all`.
If no file states a key, the host takes the default that the manifest gives.
If the manifest gives none, the host writes `not stated: <key>`, and does not load the module.

| Key | Value |
| --- | --- |
| `hot_reload` | `true` or `false`. A reload also needs `reloadable=true` in the manifest. |
| `on_error` | `"fail"` or `"skip"`. |
| `max_system_failures` | A whole number from 1, or `"none"`, which is no limit. |
| `work_limit`, `memory_limit`, `element_limit`, `init_timeout`, `reload_timeout`, `shutdown_timeout` | A whole number from 1, or `"none"`, which is no limit. A limit asks a capability of the backend, and a backend that lacks it needs `"none"`. The readme of a backend gives its capabilities. |
| `log_level` | A level, from 1 to 7. |
| `split` | How many slices each system of `BRIDGE_RUN_SPLIT` of the module runs in, from 1 to 255. With no file and no manifest that states it, the host gives 1. A split above 1 asks `BACKEND_SIDE_BY_SIDE` and `BACKEND_COPY` of the backend. |
| `scratch`, `log_ring`, `spans` | A whole number from 1. |
| `spawns`, `persistent`, `changes` | A whole number from 1, or `"none"`, which is none at all. |
| `losses` | A list of names, or `"none"`. |
| `read`, `write` | The lists of the component names that the module may read and write. |

A limit can cost time in each call of a module, and not only in the call that it bounds. The readme of a backend gives the cost of its limits.

Each key fills the field of the same name of `bridge_module_config_t` of Bridge.
Only the manifest states `abi`, `config`, `settings`, `pinned` and `reloadable`. The host refuses them in a deployment.

`[module.<table>.phases]` maps a phase of the module to a phase of the world, as `<name> = "<phase>"`. A phase with no map keeps its name.
`[module."<identity>".config]` gives the settings of one module, as `<setting> = <value>`.
A value is a text, a whole or real number, `true` or `false`, or `{ path = "<path>" }`, a path from the folder of the file.

A value can also be a list of values of one kind, for example `types = ["game:Body", "game:Team"]`. Bridge gives it to the module as a list.
A list of whole numbers and real numbers mixes two kinds, and the host refuses it. A list holds no list, no table and no path. `[]` is a list of no item.

A module with `config=none` gets its settings too. It reads them in its `init` and its `reload` only.

Only the settings that the manifest names are allowed, and each one needs a value, from a file or from the manifest.

## The end of a run

A round is quiet if the look finds no change in the content and no phase writes a record.
Before a quiet round ends a run with `live = false`, the host reads every file of the content again. If that read finds a change, the run goes on.
The run also ends at the limit of `rounds`, and when Bridge refuses a call.
A system or an observer that gives `BRIDGE_END` ends the run after its round, with each value of `live`.

A system that gives `BRIDGE_AGAIN` asks for its phase again.
If `again` names the phase, the host runs it again in the same round, until no system asks again.
A phase runs at most as many times as its cap in one round. Then the next phase runs.

At the cap, the host writes `phase <phase> asked again past its <cap> runs`.
For a phase that `again` does not name, the host writes `phase <phase> asked again, and again does not name it`.
Each of these lines is a warning, of the level 4. The host writes it and counts it as a record of that level: `[records]`.
An end that comes in the same run of a phase as `BRIDGE_AGAIN` reaches the host at a later run of a phase.
The document of the header `bridge_abi.h` of Bridge tells the statuses `BRIDGE_END` and `BRIDGE_AGAIN`.

The host writes each record whose level is `[records] written` or lower.
A record whose level is `[records] failing` or lower is a failure, and the host then exits with 1.

After the last round, the host writes these lines:

1. `still loaded:`, and each module that Bridge still holds, or `still loaded: nothing` when Bridge holds none. With no memory for the list, `still loaded: unknown, no memory`.
2. With `profile = true`, one line for each system and observer: `profile <name>: <calls> calls, <nanos> ns`.
3. With `usage = true`, one line for each key of `[budget]`: `usage <key>: <used> now, <most> at most`.
4. With `usage = true`, one line for each loaded module: `usage <identity>: <bytes> persistent, <count> systems, <count> observers, <count> entities`.
5. The host unloads each loaded module, by the pairs of `[order] unload_before`, then by identity. Bridge runs the `shutdown` of each module.
6. `destroyed: <count>`, after Bridge destroyed the world.

Bridge gives each number, and the host reads no clock.
The document of the header `bridge.h` of Bridge tells what each number counts.

### The signals

An interrupt, a termination or a hang-up stops the host.
The document of the header `os.h` of mosl tells which events of each system are such signals.

At the first signal, the host writes `a signal stops the host: a second one ends it at once`.
It finishes the round that runs, and starts no other round: `ended at round <round>: a signal stopped the run`.
Then it writes the lines of the end, and unloads each module in its order, as *The end of a run* tells. The exit status is the status of a run.
Before the run, and with `--show-config`, the host also finishes its work after the first signal.
A second signal ends the host at once, with the status 1.

## The manifest of a module

A module states its manifest in its file, as words that each end with a zero byte.

| Format | Place |
| --- | --- |
| PE, on Windows, and ELF, on Linux | The section `.bridge`. |
| Mach-O, on macOS | The section `__TEXT,.bridge`. |
| wasm | The custom section `bridge:manifest`. |

| Word | Value |
| --- | --- |
| The first word | The identity `<namespace>:<name>@<version>`, of at most 127 bytes, as Bridge takes it. |
| `abi=<number>` | Needed. The ABI of Bridge that the module was built against: a whole number from 1 to 4294967295. The host gives it to Bridge, which refuses a module of another ABI. |
| `config=<component>` or `config=none` | Needed. The component that holds the settings, or `none` for a module that reads them in its `init` and its `reload` only. |
| `pinned=true` or `pinned=false` | Needed. `true`: the systems of the module run on the thread that runs the phases. |
| `reloadable=true` or `reloadable=false` | Needed. `true`: the host can replace the module while the run goes on. |
| `settings=<names>` | The names of the settings, with a space between two names. |
| `<key>=<value>` | The default of a key of the module, for example `scratch=65536` or `read=["game:Body"]`. |
| `config.<name>=<value>` | The default of a setting. An inline table, or a value with more than 32 levels of lists and inline tables, is read as a text. A module cannot state a path here with `{ path = "<path>" }`. |

All the words of a manifest, each with its zero byte, take at most 65536 bytes. No word but the identity has a limit of its own.
The host refuses a word with no `=` after the first word. It does not read a word with a key that it does not know.

It refuses a word that it reads if the manifest states its key twice.
For `abi`, `config`, `settings`, `pinned` and `reloadable`, it writes `states <key> twice`. For a default, it writes `its file states <key> twice`.
In the message `states a <word> that cannot be`, `<word>` is the part before the first `=`, cut to its first 60 bytes.

## Messages

With no file, or a bad one, the host prints its usage:

```text
usage: bridge-host <config.toml>
       bridge-host --show-config <config.toml>
```

At each step, when the system refuses a block of memory, the host writes this line, then the failure of that step:

- `no memory left for <bytes> bytes`

Two blocks write a line of their own: a list of names, and the block that keeps the config of a module.

- `no memory left for a list of names`
- `no memory left to keep a block`

Reading the deployment:

- `cannot go into '<file>'`
- `cannot read '<file>'`
- `not stated: backend`
- `not stated: content.paths`
- `not stated: again`
- `not stated: <key>`
- `refused: <file>:<line>: <why>`
- `refused: <file>:<line>: <key>: <why>`
- `refused: <file>:<line>: <identity>: no module found is it`
- `refused: <file>:<line>: presets: a list of files`
- `refused: <file>:<line>: presets: more than 256 files`
- `refused: <file>:<line>: a value with more than 32 levels`
- `refused: <file>:<line>: again.<name>: not a name of phases`
- `refused: <file>:<line>: order.unload_before: <module> and <module> make a cycle`
- `refused: <file> names itself:`
- `refused: <key>: <value> in <file>:<line>, <value> in <file>:<line>`
- `, over <file>:<line>`
- `, named by <file>:<line>`
- `<file>.d/local.toml`

Holding one instance:

- `refused: <file>.d is no folder`
- `refused: <file> is being run`
- `<file>.d/lock`
- `cannot lock '<lock>'`

Finding the modules:

- `cannot look in '<path>'`
- `cannot look in '<path>': no memory is left`
- `cannot watch '<path>': read at each round`
- `cannot read '<file>'`
- `ignored: <path>`
- `too many files: <count> are looked at`
- `room again: each file is looked at`
- `not a module: <file>: <why>`
- `neither a wasm module nor a library`
- `no manifest`
- `states a <word> that cannot be`
- `states <key> twice`
- `its manifest does not begin with who it is`
- `its identity has more than 127 bytes`
- `its manifest has a word with no zero byte at its end`
- `its manifest has more than 65536 bytes`
- `its manifest is empty`
- `states no abi`
- `missing: <file>: <identity>, for content.gone`
- `unloaded: <identity>: <file> is gone`

Loading a module:

- `loaded: <identity>, <backend>, <file>`
- `? load <identity>, <backend>, <file>`
- `not loaded: <file>: <identity> is <file>`
- `not loaded: <file>: <identity> <why>`
- `not loaded: <file>: <identity>, <backend>, the answer was not yes`
- `not loaded: <file>: <identity>, <backend>, as content.start says`
- `not loaded: <file>: <identity>, <backend>, as content.arrive says`
- `not loaded: <file>: <identity> asks for <backend>, which the host was not given`
- `not loaded: <file>: <identity>, as content.load says`
- `not loaded: <file>: <identity> was refused`
- `not loaded: <file>: <identity>:`

Replacing a module:

- `replaced: <identity> by <identity>, <file>`
- `held: <file>: <identity>, for content.settle`
- `not replaced: <identity>: it does not say it can be`
- `not replaced: <identity>: its hot_reload is false`
- `not replaced: <file>: <identity> was refused`
- `not replaced: <file>: <identity> is another module than <identity>`
- `not replaced: <file>: <identity> <why>`
- `not replaced: <file>: <identity>:`

Running the rounds:

- `bridge_create refused`
- `phase <phase> asked again past its <cap> runs`
- `phase <phase> asked again, and again does not name it`
- `record[<level>] <identity>/<system>: <text> <number> <number>`
- `ended after <rounds> rounds, as many as it was given`
- `ended at round <round>: a module asked for the end`
- `ended at round <round>: a signal stopped the run`
- `still loaded:`
- `still loaded: nothing`
- `still loaded: unknown, no memory`
- `profile <name>: <calls> calls, <nanos> ns`
- `usage <key>: <used> now, <most> at most`
- `usage <identity>: <bytes> persistent, <count> systems, <count> observers, <count> entities`
- `destroyed: <count>`

Stopping at a signal:

- `a signal stops the host: a second one ends it at once`
- `cannot catch the signals`

Showing the deployment:

- `file <file>`
- `, the local file`
- `found:`
- `module <identity>, <backend>, <file>`
- `content.paths: <path>`
- `content.ignore: <path>`
- `order: <system> before <system>`
- `unload: <module> before <module>`
- `range <index>: <owner>, <count> ids from <index>`
- `<key> = [<names>]`
- `config = "<component>"  its file`
- `settings = "<names>"  its file`
- `pinned = <flag>  its file`
- `reloadable = <flag>  its file`
- `its file states <key>: <why>`
- `its file states <key> twice`
- `its file states no config`
- `its file states no pinned`
- `its file states no reloadable`
- `it takes no config.<name>, stated in <file>:<line>`
- `no memory is left for its phases`
- `no memory is left for its <grant>`
- `no memory is left for its <key>`
- `phases.<name>`
