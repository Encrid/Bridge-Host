# src/deployment/content_held.c

This file holds the changes of the loaded modules, and reloads them as one list.

## The held changes

`hold_change` keeps the new `handed_t` of a changed file in `next` of its slot, and notes the time in `changed_at` of the content.
A change that comes again before the reload replaces the held one.
A change that is no new build of the module drops the held one, and also restarts the wait. For example, the file then holds a module of another name.
With `content.settle` above 0, it writes `held: <file>: <identity>, for content.settle`.

## The reload of a list

`reload_held` runs once at each look, after the reads.
`gather` lists the slots with a held change, once `content.settle` milliseconds passed since the last change.
A change of each round restarts that wait. With `content.settle` at 0, the changes of one look reload at its end.

`reload_held` states each held module with `make_artifact`, and calls `reload` of the `deploy_bridge_t` once, with the whole list.
Bridge replaces the whole list or nothing: `bridge_reload` of Bridge.
So a type that only the modules of the list declare may change in one reload.

| Result | The host |
| --- | --- |
| Each module states, and Bridge reloads the list | Writes `replaced:` for each file, frees each old `handed_t`, and keeps each new one. |
| A module does not state, or Bridge refuses the list | Writes `was refused` for each file, counts a failure for each, and frees each new `handed_t`. |

Each old module keeps running when the list is refused. A reload that works adds 1 to `worked` of the content: `docs/intern/deployment/content_end.c.md`.
While a held change waits for `content.settle`, `reload_held` gives the count of the held changes as work of the look. So a run with `live = false` does not end before the reload.
A drop of a slot frees its held change: `docs/intern/deployment/content_slot.c.md`.

## Functions

| Function | Result |
| --- | --- |
| `hold_change` | Holds the new module of a changed file, or drops the held one for a null pointer. |
| `reload_held` | Reloads the held changes as one list once they settle. Gives the count of the held changes while they wait, else 0. |
