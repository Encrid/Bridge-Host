# src/inspector/rpc/rpc_page.c

This file reads the page of a list, writes a page of rows, and writes a budget.

## Functions

| Function | Result |
| --- | --- |
| `rpc_refuse(call, code, why)` | Sets the message, and gives the code. |
| `rpc_get_page(call, page)` | Reads `from` and `most` of the params. Gives 0, or `INSPECTOR_INVALID_PARAMS`. |
| `rpc_put_rows(call, page, put)` | Refuses a count past the rows of the inspector as a limit of `rows`, since the source wrote no row past them. Else writes the rows of the page with `put`, then calls `rpc_put_next`. |
| `rpc_put_next(call, page)` | Closes the list and the result with `count` and `next`. `next` is the end of the page while it is below `count`, else null. |
| `rpc_put_budget(w, name, b)` | Writes a member: the name, then an object with each field of the budget except `pad`. |
