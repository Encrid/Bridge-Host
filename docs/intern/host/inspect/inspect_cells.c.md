# src/host/inspect/inspect_cells.c

This file gives the reads of the cells, the lists and the messages.

## Functions

| Function | Result |
| --- | --- |
| `inspect_read_cells(ud, type, out, max)` | Calls `bridge_read_cells`. |
| `inspect_read_list(ud, ref, items, room)` | Calls `bridge_read_list`. |
| `inspect_read_messages(ud, type, out, len)` | Calls `bridge_read_messages`. |
