# src/save/save_out.c

This file writes the parts of a save in their order.

## 2 passes

`save_put_all` first counts the bytes, with no buffer, to write the size into the head. Then it writes the save, and its hash at the end.

## Functions

| Function | Result |
| --- | --- |
| `put_head(p, out, total)` | Writes the head. |
| `put_type(type, out)` | Writes the count of the descriptions of a type, then each one with its length first. |
| `put_body(p, out)` | Writes the types, the ids and the columns. |
| `save_put_all(p, out)` | Gives the bytes of the save. With a buffer in `out`, it writes them too. |
