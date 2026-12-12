# src/inspector/world/world_list.c

This file writes a list field: an array of its items, as `read_list` gives them.

## A list

1. The items have a given scalar type, such as `uint16_t`, or a type of the world. Another name is a bad description.
2. A room of 0 is a bad description. The head and the room of the items must fit in the struct.
3. `read_list` names the list by the entity, the type and the offset of its head in the value. It gives each item, also past the room in the row, and the room where they lie.
4. The list is an object: `count`, `room` and `items`.
5. A scalar item is written as a field of its kind. A struct, an enum or a bitmask is written one level deeper.

## Functions

| Function | Result |
| --- | --- |
| `take_item(wd, t, f, item)` | Finds the type of the items of a list, and its size. |
| `put_item(wd, item, at)` | Writes one item. |
| `put_items(wd, item, l)` | Writes the count, the room and the items of a list. |
| `world_read_list(wd, head, out)` | Reads the list whose head is at `head`, in the value of the component that is written. Writes its items, count and room into `out`. Gives the count, or -1. |
| `world_put_list(wd, t, f, value)` | Writes the list field of the struct at `value`. |
