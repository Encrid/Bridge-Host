# src/inspector/rpc/rpc_limit.c

This file gives the errors of a limit of the config, and reads the text of a request.

A limit is no fault of the inspector or of the source: a larger setting lets the request pass.
Thus each limit gives `INSPECTOR_LIMIT`, and its message names the count, the setting and its value. The message lies in `fault` of the inspector.
`docs/extern/inspector/bridge_host_inspector.h.md`, *Messages of a limit*, gives the 2 messages.

## Functions

| Function | Result |
| --- | --- |
| `rpc_refuse_limit(call, what, counts, setting)` | Refuses with the first message of a limit. `counts` holds the count and the value of the setting. |
| `rpc_refuse_past(call, what, most, setting)` | Refuses with the second message of a limit, for a count that the inspector does not know. |
| `rpc_refuse_rows(call, what, count)` | Refuses a count past `rows` of the config. |
| `rpc_refuse_describe(call, need)` | Refuses a room of descriptions and values past `describe`. The count is the bytes that the values took from the top, and `need`: the bytes of the descriptions and of the new block. |
| `rpc_read_request(call, r, len)` | Refuses a text larger than `bytes`, then reads the JSON. A text that the room of the tokens does not hold gives the limit of `tokens`. Other faults of the text give the parse error. |
