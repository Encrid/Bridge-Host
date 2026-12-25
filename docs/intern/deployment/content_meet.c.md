# src/deployment/content_meet.c

This file meets a file: it reads the manifest and either records a new module or holds the change of a loaded one.

## The meeting

`meet` reads the manifest; a loaded file goes to `replace`, and a new file keeps its path and bytes.
It keeps the path with `keep_path`: `docs/intern/deployment/content_slot.c.md`.
`meet` frees the `handed_t` of a slot before it puts the new one there. Before that, `content_forget` ends the old module if its load was refused.
A bad manifest prints `not a module` or `not loaded`.

## The replacement

`replace` gives an `enum replaced` for each changed file of a loaded module, in these steps:

1. `keep_old` keeps the old module for each reason of the list below.
2. `check_hot` takes `hot_reload` of the new module through `state_find_key`, from the files or from the manifest, with the library.
3. If `hot_reload` is `false`, the old module stays, and no failure counts. The host asks Bridge for nothing.
4. Else `hold_change` holds the new module, and the look reloads it with the other held changes: `docs/intern/deployment/content_held.c.md`.

After each other result, `hold_change` gets a null pointer. So a build that the file does not hold any more is not reloaded.

The reasons of `keep_old`:

- The new manifest is refused.
- The new module has another name. Bridge would replace the module that has this name, or refuse the whole list.
- The old manifest does not state `reloadable=true`.

Each line of `check_hot` starts with `not replaced: <file>: <identity>: `, which `state_keep_prefix` makes.

| `enum replaced` | The host |
| --- | --- |
| `REPLACED` | Holds the new `handed_t` in `next` of the slot. |
| `REPLACE_REFUSED` | Writes `was refused`, counts a failure, and frees the new `handed_t`. |
| `REPLACE_NOT_HOT` | Writes `its hot_reload is false`, and frees the new `handed_t`. |
| `REPLACE_KEPT` | Frees the new `handed_t`. `keep_old` wrote the reason. |

## Functions

| Function | Result |
| --- | --- |
| `meet` | Records a new module and gives true, or holds the change of a loaded one and gives false. |
