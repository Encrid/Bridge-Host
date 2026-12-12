# src/host/inspect/inspect_reads.c

This file gives the reads of the types and of the tables.

## Functions

| Function | Result |
| --- | --- |
| `inspect_count_types(ud)` | Calls `bridge_count_types`. |
| `inspect_describe(ud, name, index, out)` | Calls `bridge_describe`. |
| `inspect_list_tables(ud, out, max)` | Calls `bridge_list_tables`. |
| `inspect_table_types(ud, table, out, max)` | Calls `bridge_table_types`. |
| `inspect_read_column(ud, table, type, out)` | Calls `bridge_read_column`. |
