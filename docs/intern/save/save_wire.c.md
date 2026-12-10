# src/save/save_wire.c

This file writes the numbers and the names of a save, and gives its hash.

## Functions

| Function | Result |
| --- | --- |
| `save_get_width(kind)` | Gives the bytes of one item of a field kind. A text and a struct give 0. |
| `save_put(out, bytes, len)` | Writes the bytes when `out` has a buffer, and moves past them. |
| `save_put_u32(out, value)` | Writes 4 bytes. |
| `save_put_name(out, name)` | Writes the length of a name and its bytes. A null name has length 0. |
| `save_hash(bytes, len)` | Gives FNV-1a of 64 bits. |
