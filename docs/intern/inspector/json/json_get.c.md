# src/inspector/json/json_get.c

This file finds a member of an object, compares a string, and converts a whole number.

## Functions

| Function | Result |
| --- | --- |
| `json_is(r, token, text)` | Tells if the token is a string whose bytes equal `text`. A negative token gives false. |
| `json_find(r, object, key)` | Gives the token of the value of the first member with the key, or -1. A token that is no object gives -1. |
| `json_get_u64(r, token, value)` | Writes a number of digits only, from 0 to `UINT64_MAX`. Gives 0, or -1 for a sign, a fraction, an exponent or a larger number. |
| `json_get_uint(r, token, value)` | Calls `json_get_u64`, and refuses a number past `UINT32_MAX`. |

`json_find` walks the keys with `next`, so it reads no member inside a value.
