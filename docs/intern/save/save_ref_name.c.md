# src/save/save_ref_name.c

This file names the field of a reference by its place in a value, as the relay names a loss: `game:Body.aim.at`.

## The name

The type name comes first. `name_at` finds the field that holds the place, among the struct fields and the reference fields.
A struct field adds its name, and the walk goes into its type with the place inside one item. A reference field adds its name, and ends the walk.
An item of an array adds no index, as a loss names none. The listing of the references checked the depth, the sizes and the struct types before.

Fields can overlap. The walk can then go into a struct whose fields hold nothing at that place, and the name ends at that struct.

## Functions

| Function | Result |
| --- | --- |
| `find_sub(t, d, f)` | Finds the type of a struct field among the descriptions that the type holds. The listing found it before. |
| `width_of(t, d, f, sub)` | Gives the width of one item of a field: the size of its struct type, 8 for a reference, 0 for any other kind. Writes the struct type into `sub`, or null. |
| `holds(f, width, at, inside)` | Tells if a field of items of that width holds the place, and writes the place inside its item. |
| `name_at(t, d, at, out)` | Adds the name of each field down to the reference at the place. |
| `save_name_ref(t, at, out)` | Writes the name of the reference at a place of a value of the type into `out`, at most 239 bytes. |
