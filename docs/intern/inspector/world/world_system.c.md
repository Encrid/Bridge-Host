# src/inspector/world/world_system.c

This file serves `world.system`: one system or observer by its place in the list of Bridge.

## Functions

| Function | Result |
| --- | --- |
| `put_term(wd, term)` | Refuses an access or an operator past the known ones. Writes the name of the type of the term, from its description, its access and its operator. |
| `put_terms(wd, system)` | Reads the terms of the system into the rows, and writes each one. Refuses a system whose terms pass the rows. |
| `put_after(call, system)` | Reads into the rows the systems that run before it, writes their indexes, and ends the object. A list that passes the rows gives the limit of `rows`. |
| `find_system(call, index, row)` | Reads the index and the list, and copies the row at the index before the rows hold the terms. |
| `world_run_system(call)` | Writes the head, `on`, the terms and the systems before. |
