# src/net/replica/server_read.c

This file reads the world at each step of the server.

## Changes

The first step reads each table whole. A later step reads the changes since the tick of the step before it.
When the world lists more changes than `changes`, the step reads each table whole again.
Each table is listed at each step, so the server sees each id. A spot that no table holds is gone, and its change step moves.

## Functions

| Function | Result |
| --- | --- |
| `read_changes(s)` | Gives the count of changes, -2 to read each table, or -1 when the world cannot read. |
| `is_changed(s, changes, j, table)` | Tells whether a table changed. The tables and the changes are both in the order of the table ids. |
| `drop_gone(s)` | Clears each spot that this step did not see. |
| `read_tables(s, changes, tables, why)` | Reads the rows of each table. |
| `server_read(s, why)` | Reads the tick, the changes and the tables. It keeps the tick only when the read held. |
