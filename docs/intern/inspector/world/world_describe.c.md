# src/inspector/world/world_describe.c

This file reads a description of the source into the room, and checks that it holds together.

## A description

1. `world_describe` asks the size, with a room of 0 bytes, at the first free byte of the room.
2. A size above the free bytes, cut up to a multiple of 8, gives `INSPECTOR_INTERNAL`.
3. The second call writes the description. A size that changed is refused.
4. `check_type` checks that the head, the fields, the constants and the name lie inside the description.
5. The description keeps its bytes until the caller sets `used` back.

Each offset of a description counts from its first byte, so a check compares offsets with the size only.

## Functions

| Function | Result |
| --- | --- |
| `in_room(at, len, size)` | Tells if `len` bytes from `at` end inside `size`, with no overflow. |
| `check_type(t)` | Tells if a description holds its head, its fields at a multiple of 4, and its constants at a multiple of 8. |
| `world_text(t, at, len)` | Gives the first byte of a text of the description, or null when it lies outside. |
| `world_describe(wd, name, index, t)` | Reads the type of the name, or of the index when the name is null. Gives 0, `WORLD_NONE`, or the code of an error. |
| `world_bad(wd)` | Gives `INSPECTOR_SOURCE_REFUSED` for a description that is refused or bad. |
