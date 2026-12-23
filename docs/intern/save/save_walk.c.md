# src/save/save_walk.c

This file walks the columns of a save, first to check them, then to write them.

## 2 walks

The first walk writes nothing. It checks that each row, each value and each list fits the bytes, and that the columns end at the hash.
It also counts the rows of each type, and the rows of a toggle that are off.
The second walk copies each saved value, empties the heads of its lists, and relays it into the layout of the world.
The relayed value goes to `attach` with its lists after it, on the new id of its place: `save_list_put.c`. A type that the world lacks is read past.

A row of a toggle holds its bit after its place. A bit past 1 is a fault. When the type of the world is a toggle, `set_on` writes the bit.

## Functions

| Function | Result |
| --- | --- |
| `carry_row(l, t, place)` | Relays the value, remaps its references, places its lists, attaches it, then sets the bit of a toggle. Gives false when the target refuses. |
| `read_row(l, t, write)` | Reads one row, and carries it on the second walk. Gives false for a fault. |
| `read_column(l, t, write)` | Lists the lists of a type. When it writes, it also lists the references and the lists of its type in the world, and matches them: `save_list_map.c`. Then it reads each of its rows. |
| `save_walk(l, write)` | Walks each column. A row with no memory for its lists refuses with `no memory`. |
