# src/inspector/serve/serve_ends.c

This file tells when a connection with no answer stays open.

The read tells the end of the connection when the other end sends no more. That client can still wait for its answer.
So a whole request keeps its connection until a serve answers it. With a cut request, the end closes the connection.

The test program `inspector-serve-rules-cut` holds the same function without the request, in place of this file.

## Functions

| Function | Result |
| --- | --- |
| `serve_goes_on(open, whole)` | Tells if a connection stays: its sending side is open, or its request is whole. |
