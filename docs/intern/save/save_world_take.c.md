# src/save/save_world_take.c

This file takes the tables and the rows of the world.

## Functions

| Function | Result |
| --- | --- |
| `take_tables(w)` | Reads the count of the tables, takes their memory and the counts, and reads them. |
| `take_room(w)` | Sets the first row of each type from the counts, and takes the rows. Refuses more than 2^32 rows. |
| `check_full(w)` | Refuses a second walk that wrote fewer rows than the first counted. |
| `save_take_rows(w)` | Takes the tables, counts the rows, takes the room, and writes the rows. |
