# src/host/inspect/inspect_changes.c

This file wraps `bridge_read_tick` and `bridge_read_changes` for the source of the inspector.

## Functions

| Function | Result |
| --- | --- |
| `inspect_read_tick(ud)` | Calls `bridge_read_tick`. |
| `inspect_read_changes(ud, since, out, max)` | Calls `bridge_read_changes`. |
