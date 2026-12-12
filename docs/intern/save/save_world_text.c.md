# src/save/save_world_text.c

This file checks and reads the lists and texts of the rows.

## Functions

| Function | Result |
| --- | --- |
| `check_row(w, type, count, row)` | Reads each list and text of a row. Refuses one that `read_list` refuses. |
| `save_check_texts(w)` | Lists the lists and texts of each type, and checks each of its rows. |
| `save_world_get_list(ud, type, id, at, items)` | Points at the items of a list, as `get_list` of the source. The open checked it. |

The open checks each list, so a save never meets a refused read. Bridge bounds the count by the room of the list.
