# src/inspector/rpc/rpc_answer.c

This file reads a request, runs its method, and writes the answer.

## The answer

1. `inspector_answer` reads the text with `rpc_read_request`. A refused text gives its error, with a null id.
2. `check_request` checks the envelope in this order: a batch, an object, the id, `jsonrpc`, and `method`.
3. `run_request` checks `params`, finds the method, writes the head of the answer, and runs the method.
4. An error of the method, or a full room, starts the answer again as an error. A full room gives the limit of `room`.
5. A request object with no `id` gives 0 bytes, whatever its answer was.

The id is checked before `jsonrpc`. Thus an error of `jsonrpc` repeats a valid id.

## Functions

| Function | Result |
| --- | --- |
| `put_head(call, member)` | Writes `jsonrpc`, the id as the request wrote it or `null`, and the key of `member`. A string id keeps its quotes. |
| `put_error(call, code, message)` | Writes an error answer from the start of the room. Gives its bytes, or 0 when it does not fit. |
| `check_request(call)` | Gives the message of an invalid request, or null. Sets `id` and `params`. |
| `run_request(call)` | Gives the bytes of the answer of a valid JSON text. |
| `inspector_answer(in, request, len, answer)` | Points `*answer` at the room of the answer, after the room of the descriptions, and gives the size of the answer, or 0. |
