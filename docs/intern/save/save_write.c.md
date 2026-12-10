# src/save/save_write.c

This file gives `save_size` and `save_write`.

## Functions

| Function | Result |
| --- | --- |
| `save_size(s)` | Plans the save and counts its bytes. Gives 0 when no memory is left. |
| `save_write(s, bytes, len)` | Counts the bytes, then writes them when `len` holds them. Else it gives 0. |
