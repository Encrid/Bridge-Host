# src/inspector/serve/serve_slot.c

This file serves one connection.

## A slot

1. A slot with no answer reads each byte that came, up to its room. Its room holds each request that `inspector_http_read` takes.
2. The slot writes the head and the answer into its room. It does this when the request is all there and the serve may still answer.
3. A slot with an answer writes at most `write` bytes, and the system can take fewer. It closes when the answer is all written, or when the system refuses.
4. A slot whose connection ended before its request is whole closes. With a whole request it waits for its answer: `serve_ends.c`.
5. A request with a wrong header `Host` gets the status 403, with no body: `inspector_http_is_host`.

## Functions

| Function | Result |
| --- | --- |
| `read_more(v, slot)` | Reads until no byte waits or the room is full. Gives false when the connection ended. |
| `answer(v, slot, h)` | Checks the host of the request. Writes the head of the status, and the answer of the inspector for a status of 200. |
| `write_out(v, slot)` | Writes the rest of the answer, at most `write` bytes. Gives true while some of it is left. |
| `serve_slot(v, slot, may)` | Serves the slot once. Gives 1 when it answered a request. |
