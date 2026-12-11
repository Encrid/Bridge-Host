# src/inspector/json/json_nest.c

This file reads an object and an array.

## The members

1. `read_nest` takes the token, and checks the depth.
2. An empty object or array ends at once.
3. Else `read_members` reads a member, then a comma or the closing byte, until the closing byte.
4. Each member of an object is a string, a colon and a value. A comma before the closing byte is refused.

## Functions

| Function | Result |
| --- | --- |
| `read_member(r, keyed)` | Reads a value, after a key and a colon when `keyed` is true. |
| `read_members(r, t, close, keyed)` | Reads each member, and counts them in `size`. |
| `read_nest(r, kind)` | Reads an object or an array. Gives -1 past `JSON_DEPTH_MOST` levels. |
| `json_read_object(r)` | Reads an object. |
| `json_read_array(r)` | Reads an array. |
