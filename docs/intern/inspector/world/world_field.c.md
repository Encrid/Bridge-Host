# src/inspector/world/world_field.c

This file writes one field of a struct: a scalar, a value of a declared type, or an array of them.

## A field

1. A kind outside the field kinds is a bad description. A list goes to `world_put_list`.
2. An enum, a bitmask or a struct reads the description of its type by name. It goes after the descriptions in the room.
3. The items of the field must end inside the size of the struct.
4. A field with a `count` is an array. For `char`, it ends at its first zero, as a string.
5. The room drops the descriptions of the field after it.

## Functions

| Function | Result |
| --- | --- |
| `world_field_type(wd, t, f, sub)` | Reads the declared type of a field. A name that is empty, longer than 127 bytes, outside the description or not in the world is a bad description. |
| `put_element(wd, item, at)` | Writes one item: a scalar, or a value one level deeper. |
| `put_items(wd, item, at)` | Writes the items of an array. |
| `is_declared(kind)` | Tells if a field kind names a declared type. |
| `world_put_field(wd, t, f, value)` | Writes the field of the struct at `value`. |
