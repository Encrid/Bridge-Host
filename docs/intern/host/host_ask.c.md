# src/host/host_ask.c

This file answers the question that the library asks for a module with `"ask"`: `docs/intern/deployment/content_arrive.c.md`.

`host_ask` reads one line of the standard input, and gives true only for `yes`.
`is_yes` reads the line one character at a time, and keeps no copy of it. Thus a line has no limit of length.

## Functions

| Function | Result |
| --- | --- |
| `is_yes` | True if the line is `yes`. |
| `host_ask` | The answer of the line. |
