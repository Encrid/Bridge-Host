# src/inspector/http/http_head.c

This file writes the head of an answer.

## Functions

| Function | Result |
| --- | --- |
| `get_reason(status)` | Gives the reason of the status. A status that the inspector does not give is `Bad Request`. |
| `inspector_http_write_head(status, body_len, out, cap)` | Writes the head with `snprintf`. A head larger than `cap` gives 0. |
