# src/save/save_world_text.c

This file checks and reads the texts of the rows.

## Functions

| Function | Result |
| --- | --- |
| `check_row(w, t, row)` | Reads each text of a row. Refuses a text that `read_text` does not give. |
| `save_check_texts(w)` | Checks each row of each type. |
| `save_world_get_text(ud, cell, text)` | Points at the bytes of a text, as `get_text` of the source. The open checked it. |

The open checks each text, so a save never writes a text that the arena does not hold.
