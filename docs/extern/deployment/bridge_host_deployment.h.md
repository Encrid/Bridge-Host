# include/deployment/bridge_host_deployment.h

This header gives the reader of the deployment files, for a host that embeds Bridge: `docs/usage/deployment.md`.
The rules of the files are those of `bridge-host`: `docs/usage/host.md`, *The deployment file*.

## The lines

The library writes its lines, such as each refusal, through 2 functions that the host defines.
`say_part` adds a part to the line, and `say` adds its last part and ends it. Both take a format of `printf`.

## The deployment

`deploy_open` reads the file of a path, its presets and its local file. It checks each key, then takes what Bridge and the host need.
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
| `load`, `reload`, `unload` | The calls of `bridge_load`, `bridge_reload` and `bridge_unload` on the world of the host, with their results. |
| `ask` | The answer of the host for a module with `"ask"`, or a null pointer for no. |
| `ud` | The data of the host. |

`deploy_content_open` makes the content of a deployment, with the slots of `content.files` files. It gives a null pointer with no memory.
`deploy_content_look` looks at the content, and loads, replaces and unloads the modules that its files hold. It gives the work that it did, or -1 when a path refuses the look.
A look that gives -1 loads no module. The host can look again, with any kind of look:

- The next look also loads the modules that this one met, and reads the path that failed whole.
- While a path fails, each look gives -1 and writes its line. No module of any path loads until the path can be read again.
- After a first look that gave -1, the next look is a first look. It uses `content.start`, and refuses the names that it did not find.

| Kind of look | Work |
| --- | --- |
| `DEPLOY_LOOK_FIRST` | The first look: it reads each path whole, starts the watches, and uses `content.start`. Then it refuses each name of a module that it did not find. |
| `DEPLOY_LOOK_NOTICES` | A later look: it reads the files that the watches name, and uses `content.arrive`. A path that is a file has a watch of its folder. |
| `DEPLOY_LOOK_ALL` | A later look that reads each path whole. |

`deploy_content_failed` gives the count of its failures, such as a refused reload. `deploy_content_unload` unloads each loaded module, by `order.unload_before`.
`deploy_content_close` frees the content, and a null pointer is allowed. Close it before its deployment.

## The files of a host

A host can read its own files with the rules of a deployment: presets, a local file, and each file over its presets.
`deploy_files_open` reads them with no check of their keys. It gives a `deploy_files_t`, or a null pointer.

| Function | Result |
| --- | --- |
| `deploy_files_find` | The value of a key of `depth` names, or a null pointer. A key that 2 presets state 2 ways is refused. A key that no file states writes no line. |
| `deploy_files_path` | The whole path of a text of the key, relative to the folder of the file that holds it, or a null pointer. Free it with `free`. |
| `deploy_files_names` | The names under a table, of each file. Free its `names` with `free`. |
| `deploy_files_close` | Nothing. It frees the files, and a null pointer is allowed. |
