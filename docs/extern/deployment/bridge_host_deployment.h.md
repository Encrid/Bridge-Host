# include/deployment/bridge_host_deployment.h

This header gives the reader of the deployment files, for a host that embeds Bridge: `docs/usage/deployment.md`.
The rules of the files are those of `bridge-host`: `docs/usage/host.md`, *The deployment file*.

## The lines

The library writes its lines, such as each refusal, through 2 functions that the host defines.
`say_part` adds a part to the line, and `say` adds its last part and ends it. Both take a format of `printf`.

## The deployment

`deploy_open` reads the file of a path, its presets and its local file. It checks each key, then takes what Bridge and the host need.

Each path is UTF-8. On Windows, the path of the deployment, of a preset and of the content can be past 260 characters. The `library` of a backend and the copy of a module cannot.
The local file can be absent. If a file or a folder is at its path and does not read, `deploy_open` refuses the deployment.

`copies` names the folder where the backend `native` copies its modules. A deployment with no `copies` is refused.
It gives a `deploy_t`, or a null pointer after it wrote each refusal. `deploy_close` frees a `deploy_t`, and a null pointer is allowed.

`deploy_get` gives the `deploy_view_t` of a deployment. It lives as long as the deployment.

| Field | Content |
| --- | --- |
| `world` | The `bridge_config_t` for `bridge_create`, with its backends, its phases and the pairs of `order.before`. |
| `again` | For each phase, how many times it may run in one step. 0 is a phase that `again` does not name. |
| `unloads` | The `unload_count` pairs of `order.unload_before`: the first module unloads before the second. |
| `files` | `content.files`, the limit of the files of a look. |
| `paths` | The `path_count` paths of `content.paths`, each counted from the folder of its own file. |
| `ignore` | The `ignore_count` paths of `content.ignore`. |
| `depth` | `content.depth`, the levels of the folders to read. |
| `rounds`, `live` | The limit of the rounds and the choice to run when a round is quiet, for a host that has rounds. |
| `usage` | `checks.usage`, the report of the budget at the end. |
| `written`, `failing` | The levels of the records that the host writes, and that count as failures. |

## The content

The content looks at the modules of a deployment, loads them, replaces them, and unloads them, with the code of `bridge-host`.
The host gives the calls of Bridge in a `deploy_bridge_t`, so the library runs in the loop of the host.
Each call gets `ud` first. Thus a host can add to a module, such as a setting of its own, before Bridge loads it.

| Field of `deploy_bridge_t` | Content |
| --- | --- |
| `load` | Calls `bridge_load` on the world of the host. Gives 0 when the module is in the world, also when the world stopped at the end of the load. Else it gives another value. |
| `reload` | Calls `bridge_reload` on the world of the host. Gives 0 when each new module is in the world, also when the world stopped at the end of the reload. Else it gives another value, and each old module stays. |
| `unload` | Calls `bridge_unload` on the world of the host. Gives 0 when the module is no longer in the world. |
| `forget` | Tells the end of a module whose `load` was refused: *The end of a module*. A null pointer is allowed, and changes nothing else. |
| `ask` | The answer of the host for a module with `"ask"`, or a null pointer for no. |
| `ud` | The data of the host. |

`bridge_load` and `bridge_reload` also give 1 when the module is in place, but the world stopped at the last barrier. So after a 1, the host asks `bridge_list_modules` for the name.
The module is new if the address of its identity is not the address of before the call. Compare the address only: do not read the old one.
After such a 0, the next bytes of the file go to `reload`, and a file that goes gives `unload`. Both can repair the world.

`deploy_content_open` makes the content of a deployment, with the slots of `content.files` files. It gives a null pointer with no memory.
`deploy_content_look` looks at the content, and loads, replaces and unloads the modules that its files hold. It gives the work that it did, or -1 when a path refuses the look.
A look that gives -1 loads no module. The host can look again, with any kind of look:

- The next look also loads the modules that this one met, and reads the path that failed whole.
- A path fails if it never read before and still does not read, or if no memory is left for the list of a folder. While it fails, each look gives -1 and writes its line.
- No module of any path loads until that path can be read.
- A path that read before, and then goes or does not open, does not fail. Only the modules of a path that goes unload: *The end of a module*.
- After a first look that gave -1, the next look is a first look. It uses `content.start`, and refuses the names that it did not find.

| Kind of look | Work |
| --- | --- |
| `DEPLOY_LOOK_FIRST` | The first look: it reads each path whole, starts the watches, and uses `content.start`. Then it refuses each name of a module that it did not find. |
| `DEPLOY_LOOK_NOTICES` | A later look: it reads the files that the watches name, and uses `content.arrive`. A path that is a file has a watch of its folder. |
| `DEPLOY_LOOK_ALL` | A later look that reads each path whole. |

`deploy_content_failed` gives the count of its failures, such as a refused reload. `deploy_content_unload` unloads each loaded module, by `order.unload_before`.
`deploy_content_close` frees the content, and a null pointer is allowed. Close it before its deployment.

### The end of a module

The library gives a module to `load`, and tells its end 1 time. So a host can keep what it knows of a module until then, also when Bridge refused the load.

| Result of `load` | The end |
| --- | --- |
| 0 | `unload` gets the identity. |
| Another value | `forget` gets the identity, and never `unload`. |

`forget` gives nothing back, and cannot fail. The library calls it:

- when the file of the module goes, or when its bytes change
- when the library gives a module of the same name to `load`, from the same file or from another one: `forget` comes before that `load`
- in `deploy_content_unload`, after the unloads

Thus the host knows at most 1 module of a name. A reload that gives 0 ends the old identity, and the new one takes its place.
A file whose new bytes hold a module of another name replaces nothing. The old module stays, until its file goes.
A module that `content.load`, `ask` or a missing backend left out was never given to `load`, so it gets no end.

A loaded module gets its `unload` only after its file was absent for `content.gone` milliseconds: `docs/usage/host.md`. Until then, each look counts the missing file as work.

`unload` can also be refused, for example when an error stopped the world. The module then still runs, and the library keeps it.
It asks again at the end of a look, but only after a later `load`, `reload` or `unload` gave 0.
It does not ask while the path or a folder in it does not open. If the file comes back first, the module goes on, and new bytes go to `reload`.

New bytes are bytes that differ from the last ones that the library read of the file.
After a refused `unload`, they are bytes that differ from those of the running module, also when the library read them before.
A file can get other bytes, and then the bytes of the running module again. The library calls `reload` for these too, since that brings back a stopped module.
When a file came back and goes again, the library waits for `content.gone` again, and then asks.
`deploy_content_unload` asks 1 time for each loaded module, and keeps none of them.

The line `unloaded: <identity>: <file> is gone` comes only when `unload` gave 0. The library writes no line for a refused `unload`: the records of Bridge tell why.

`identity` is the whole text with its version, as `load` got it in `cfg.identity`. It is good only during the call.
Each call comes on the thread that calls `deploy_content_look` or `deploy_content_unload`, during that call.

## The files of a host

A host can read its own files with the rules of a deployment: presets, a local file, and each file over its presets.
`deploy_files_open` reads them with no check of their keys. It gives a `deploy_files_t`, or a null pointer.
It refuses the files that go past the 2 limits of a deployment: `docs/usage/host.md`, *The files*.

| Function | Result |
| --- | --- |
| `deploy_files_find` | The value of a key of `depth` names, or a null pointer. A key that 2 presets state 2 ways is refused. A key that no file states writes no line. |
| `deploy_files_path` | The whole path of a text of the key, relative to the folder of the file that holds it, or a null pointer. Free it with `free`. |
| `deploy_files_names` | The names under a table, of each file. Free its `names` with `free`. |
| `deploy_files_close` | Nothing. It frees the files, and a null pointer is allowed. |
