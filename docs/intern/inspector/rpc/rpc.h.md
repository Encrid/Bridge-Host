# src/inspector/rpc/rpc.h

This header gives the state of an inspector, and the state of one request.

| Field of `struct inspector` | Content |
| --- | --- |
| `source` | A copy of the calls of the host. |
| `identity` | The module whose grants each change uses, or null when the inspector only reads. |
| `tokens`, `tokens_most` | The room for the tokens of one request. |
| `rows`, `rows_most` | The room for the rows of one call of the source. Each slot has the size of the largest row, `bridge_module_usage_row_t`. |
| `places` | The place in the list of Bridge of each kept row of `world.systems` and `world.observers`, and the types of a table of `world.tables`. It holds `rows_most` items. |
| `described`, `describe` | The room for the descriptions, and its free size. A value that a method takes from its top lowers `describe` until the method ends. The room for the answer, of `room` bytes, follows it in the same block. |
| `describe_most` | The size of the room for the descriptions, from the config. A message of a limit names it. |
| `pad` | Unused. |
| `bytes` | The most bytes of a request. |
| `page` | The default and the largest `most`. |
| `fault` | The room for a message of an error that a method makes, such as the fault of a query or a limit. |

| Field of `rpc_call_t` | Content |
| --- | --- |
| `in` | The inspector. |
| `r` | The tokens of the request. |
| `w` | The writer of the answer. |
| `id` | The token of the id, or -1. |
| `params` | The token of the params, or -1. |
| `error` | The message of an error that a method gives. |

`rpc_page_t` holds `from` and `most` of a list, `count`, the rows that the source gave, and `size`, the bytes of one row.
`rpc_put_row_t` writes one row, with a comma first unless `first` is true. `rpc_method_t` binds the name of a method to its `rpc_run_t`.
A method writes its result and gives 0, or gives the code of an error and sets `error`.

`RPC_TOKENS_LEAST` is 16, and `RPC_PAGE_DEFAULT` is 64. `RPC_BYTES_DEFAULT` and `RPC_ROOM_DEFAULT` are 65536.
`RPC_DESCRIBE_DEFAULT` is 16384. The methods of the world are in `src/inspector/world`.
