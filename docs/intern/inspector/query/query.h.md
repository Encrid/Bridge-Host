# src/inspector/query/query.h

This header gives the state of a read of a query, and the functions that read its parts.

## query_read_t

| Field | Content |
| --- | --- |
| `text` | The text of the query. |
| `at` | The place of the next character to read, from 0. |
| `start` | The place of the operator of the last term read, after its access. |
| `q` | The query of the caller, which gets the terms and the fault. |

Each function that reads a part moves `at` past it. Each one gives true for a fault, after it wrote the fault.
