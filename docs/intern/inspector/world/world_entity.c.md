# src/inspector/world/world_entity.c

This file writes `world.entity`: the components of one entity.

## An entity

1. `find` looks for the id in each table that `list_tables` gave.
2. For an entity in a table, `put_columns` writes the column of each type of the table at its row.
3. `world_put_cells` adds each cell of the entity outside the tables.
4. An id with no table and no cell gives `INSPECTOR_INVALID_PARAMS`.

## Functions

| Function | Result |
| --- | --- |
| `find_row(t, p)` | Sets the table and the row of the id, when the table holds it. |
| `world_find_place(call, p)` | Reads the tables, and looks for the id in each one. |
| `put_column(wd, p, type)` | Writes the head, `on` for a toggle, and the value at the row, which names the lists that it reads. A tag has no base, and gives `true`. |
| `put_columns(wd, p)` | Reads the types of the table with `world_take_types`, and writes a component for each one. |
| `world_run_entity(call)` | Writes the id, the table or null, and the components. |
