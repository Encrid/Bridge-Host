# src/deployment/content_take.c

This file lists the files that a look loads.

`order_files` sorts them by identity, then by path.

## Functions

| Function | Result |
| --- | --- |
| `content_take_found` | Puts each slot with the note `found` into the list `found` of the content, clears the note, and gives their count. A slot comes 1 time, also when a look read it 2 times. |
