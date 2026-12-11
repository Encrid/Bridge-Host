# src/save/save_keep.c

This file keeps the names and the fields that the open reads.

## 2 reads

The first read of the types only counts the fields and the bytes of the names. The open takes the memory, then reads again and writes.
A second read that needs more room than the first one counted sets `over`, and writes nothing more.

## Functions

| Function | Result |
| --- | --- |
| `save_keep(w, text)` | Copies a string, with its zero, into the names. Gives its place, or null while it only counts. |
| `save_put_field(w, f, path, type)` | Keeps the path and the declared type, then the field. |
