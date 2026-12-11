# src/inspector/rpc/rpc_usage.c

This file gives the method `world.usage`.
It reads the page, then the usage of each module, then the 2 budgets. A refusal of either call gives the same error.

## Functions

| Function | Result |
| --- | --- |
| `put_usage_row(w, row, first)` | Writes the identity of one module and each count of its usage. |
| `take_usage(call, used, most)` | Calls the source for the rows and the budgets. Gives the count of the rows, or -1. |
| `rpc_run_usage(call)` | Writes the 2 budgets, then a page of the usage of the modules. |
