# include/net/bridge_host_net_world.h

This header gives `net_world_t`: each call that the net part makes on a world.
The chain, the join and the replication call a world only through it, so `net.a` needs no link with Bridge.
A host of Bridge fills each call with the call of Bridge of the same task, and gives the world as `ud`.

## NET_CHANGED_ROWS

`NET_CHANGED_ROWS`, `UINT32_MAX`, is the `type` of an item of `read_changes` that tells that the rows of a table changed.
It has the value of `BRIDGE_CHANGED_ROWS`.

## NET_EDIT_ATTACH and NET_EDIT_DESTROY

`NET_EDIT_ATTACH`, 1, and `NET_EDIT_DESTROY`, 3, are the kinds of edit that the replication writes.
They have the values of `BRIDGE_EDIT_ATTACH` and `BRIDGE_EDIT_DESTROY`.

## net_changed_t

`net_changed_t` is one item of `read_changes`, with the layout of `bridge_changed_t`.

| Field | Content |
| --- | --- |
| `table` | The id of a table. 0 for a type that storage keeps out of the tables. |
| `type` | The index of a type whose column changed, or `NET_CHANGED_ROWS`. |

## net_table_t

`net_table_t` is one table of `list_tables`, with the layout of `bridge_table_row_t`.

| Field | Content |
| --- | --- |
| `table` | The id of the table. |
| `rows` | How many rows the table holds. 0 for a kept table. |
| `ids` | The entity id of each row, in the order of the rows. Null for a kept table. |
| `kept` | 1 for an empty table that storage keeps. Else 0. |
| `pad` | Zeros. |

A kept table counts in `tables` of the config, as each other table does.

## net_column_t

`net_column_t` is one column of `read_column`, with the layout of `bridge_column_t`.

| Field | Content |
| --- | --- |
| `base` | The value of row 0. Row `i` is at `base` plus `i` times `stride`. |
| `bits` | For a toggle, a bit for each row. Else null. |
| `stride` | The size of the type in bytes. |
| `rows` | How many rows the table holds. |

## net_edit_t

`net_edit_t` is one edit of `write`, with the layout of `bridge_edit_t`.

| Field | Content |
| --- | --- |
| `kind` | `NET_EDIT_ATTACH` or `NET_EDIT_DESTROY`. |
| `type` | The index of the type. |
| `id` | The entity id. |
| `value` | For an attach, the bytes of the value. |

## net_found_t

`net_found_t` is what `find_type` tells of a type.

| Field | Content |
| --- | --- |
| `index` | The index of the type in the list of the world. |
| `size` | The size of the type in bytes. |
| `table` | True when storage keeps the type in the tables. |
| `pad` | Unused. |

## net_world_t

`net_world_t` holds the calls. A part checks at its open that each call it needs is set.

| Call | Call of Bridge | Result |
| --- | --- | --- |
| `read_tick(ud)` | `bridge_read_tick` | The tick of the world, or -1. |
| `take_image(ud, at, len)` | `bridge_take_image` | The length of a full image. A null `at` asks only the length. -1 if the world refuses. |
| `take_delta(ud, since, at, len)` | `bridge_take_delta` | The length of a delta since the tick `since`, as `take_image` gives it. The world needs `track_changes`. |
| `checksum(ud, out)` | `bridge_checksum` | 0, with the checksum of the state of the world in `out`. -1 if the world refuses. |
| `apply(ud, at, len)` | `bridge_apply_image` | 0 when the world holds the state of the image. Not 0 when the world refuses it. |
| `seed(ud, at, len)` | `bridge_seed_image` | 0 when the world takes the storage ids of the image. Not 0 when the world refuses it. |
| `load(ud)` | `bridge_load` of each module | 0 when each module of the game loaded, in the order of the image. |
| `find_type(ud, name, out)` | `bridge_count_types`, then `bridge_describe` of each index | 1 with the type of that name in `out`, 0 when no type has it, -1 if the world cannot read. |
| `read_changes(ud, since, out, max)` | `bridge_read_changes` | How many items changed at or after the tick `since`, as Bridge orders them. -1 if the world cannot read. |
| `list_tables(ud, out, max)` | `bridge_list_tables` | How many tables hold a row, by id. -1 if the world cannot read. |
| `read_column(ud, table, type, out)` | `bridge_read_column` | 1 with the column, 0 when the table does not hold the type, -1 on a fault. |
| `spawn_at(ud, ids, count)` | `bridge_spawn_at` | 0 with each entity made at its id, not 0 with none. |
| `write(ud, identity, edits, count)` | `bridge_write` | 0 or `BRIDGE_WRITE_SKIPPED` when the edits applied, 1 when none did. |
| `run(ud, step, input)` | `bridge_run_phase` of each phase of a step | 0 when the step ran, with the input of the host for it. |
| `ud` | The world | The first argument of each call. |

The host finds a type by its name, since a load, an unload and a reload change each index.
So a host loads no module while a replication is open: the replication keeps the indices of its open.
