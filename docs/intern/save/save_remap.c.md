# src/save/save_remap.c

This file sets each reference of a loaded value to the id that the load gave its entity.

## The remap

The saved ids are in order, so `find_place` finds the place of an id in the save by a binary search.
`save_remap` reads each reference of the value in the layout of the world, after the relay.
A place in the save gives the id that the spawns wrote into the map. With no place, the reference is 0.
`note_cut` counts each reference that pointed outside the save, and adds the path of its field to `cut` one time, with `save_name_ref`.
The places of the references come from the description of the type in the world, so a reference that the relay moved is still found.

## Functions

| Function | Result |
| --- | --- |
| `find_place(l, id)` | Gives the place of an id among the saved ids, or `SAVE_NONE`. 0 has no place. |
| `note_cut(l, t, at)` | Counts a cut reference, and names its field in the result when the name is not there yet. |
| `save_remap(l, t)` | Sets each reference of the value of the load. |
| `save_count_refs(l, t)` | Counts the references of the type in the world, and keeps the largest count. Gives 1 for a bad description of the target. |
| `save_take_refs(l, t)` | Writes the places of the references of the type in the world into the room of the load. |
