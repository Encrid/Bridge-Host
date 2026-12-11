# src/save/save_walk.c

This file walks the columns of a save, first to check them, then to write them.

## 2 walks

The first walk writes nothing. It checks that each row, each value and each text fits the bytes, and that the columns end at the hash.
The second walk builds each value of the world: zero first, then each saved field that the world has, cut to the shorter count.
A text goes through `put_text`. The value goes to `attach`, on the new id of its place.

A row of a toggle holds its bit after its place. A bit past 1 is a fault. When the type of the world is a toggle, `set_on` writes the bit.

## Functions

| Function | Result |
| --- | --- |
| `read_value(l, f, write, w)` | Reads one saved field, and writes it into the value when the world has it. |
| `attach_row(l, t, w, place)` | Attaches the value, then sets the bit of a toggle. Gives false when the target refuses. |
| `read_row(l, t, write)` | Reads one row. Attaches its value on the second walk. Gives false for a fault. |
| `read_column(l, t, write)` | Reads each row of one type. |
| `save_walk(l, write)` | Walks each column. |
