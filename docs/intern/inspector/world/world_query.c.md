# src/inspector/world/world_query.c

This file serves `world.query`: the ids of the entities that Bridge matches for the terms of a text.

## Functions

| Function | Result |
| --- | --- |
| `find_slot(ud, name, len)` | Gives the slot of a name: the index of its type in the descriptions of the source, or `INSPECTOR_NO_SLOT`. Keeps the first error of the source in `code`. |
| `get_text(call, text)` | Copies the string `query` with a zero at its end, and refuses an escape or a length past the room. |
| `compile(call, out, count)` | Compiles the text with `inspector_compile`, and copies each term into a `bridge_system_term_t`. A fault of the text gives its message, kept in `fault` of the inspector. |
| `put_ids(call, page, count)` | Refuses a page that ends past the rows as a limit of `rows`. Writes the ids of the page, `count` and `next`. |
| `world_run_query(call)` | Reads the page, compiles the text, and gives the terms to `match`, with the rows as the room for the ids. |
