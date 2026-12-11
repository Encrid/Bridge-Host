# src/save/save_flat.c

This file turns the fields of a description into the flat fields of a save.

## The paths

A field of a nested struct takes the path of its struct, a dot, and its name: `pos.x`.
An item of an array of structs takes its index: `pts[1].y`. Each path holds at most 255 bytes.

## Functions

| Function | Result |
| --- | --- |
| `push(fl, text, len)` | Adds a text to the path. Refuses a path past 255 bytes. |
| `add_items(fl, f, sub)` | Walks each item of a struct field, at its base. Refuses an item past the size of the type. |
| `add_struct(fl, d, f)` | Reads the type of a struct field, and walks its items. Refuses a type deeper than 8 levels. |
| `add_field(fl, d, f)` | Adds the name of a field to the path, then walks it as a struct or as items. |
| `save_flatten(fl, d)` | Walks each field of a description. |
