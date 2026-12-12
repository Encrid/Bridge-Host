# src/inspector/query/query_name.c

This file reads the name of a type, and finds its slot.

## The name

A name is each character that `query_is_name_char` takes, from the first one after the spaces.
A name of 1 to `INSPECTOR_NAME_MOST` characters goes to `find` of the caller. Each other length is a fault, and `find` gets no call.
The column of each fault is the first character of the name.

## Functions

| Function | Result |
| --- | --- |
| `query_is_name_char(c)` | Gives true for a character of a name: not 0, a space, a tab, a comma, a bracket, a parenthesis, `!`, `?`, `~` or `\|`. |
| `fail_name(r, len)` | Writes the fault of an empty name, of a long name, or of a name that is no type. Gives true. |
| `query_read_name(r, term)` | Reads the name, and writes its slot into `slot`. Gives true for a fault. |
