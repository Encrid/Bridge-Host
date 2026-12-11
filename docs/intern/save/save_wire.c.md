# src/save/save_wire.c

This file writes the numbers of a save, and gives its hash.

## Functions

| Function | Result |
| --- | --- |
| `save_put(out, bytes, len)` | Writes the bytes when `out` has a buffer, and moves past them. |
| `save_put_u32(out, value)` | Writes 4 bytes. |
| `save_hash(bytes, len)` | Gives FNV-1a of 64 bits. |
