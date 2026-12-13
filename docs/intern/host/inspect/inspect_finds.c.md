# src/host/inspect/inspect_finds.c

This file gives the finds of the world: the entities that a query matches, and one value of one entity.

## Functions

| Function | Result |
| --- | --- |
| `inspect_match(ud, query, out, max)` | Calls `bridge_match`. |
| `inspect_read_value(ud, id, type, out)` | Calls `bridge_read_value`. |
