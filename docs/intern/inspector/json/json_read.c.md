# src/inspector/json/json_read.c

This file reads one value of JSON, and the whole text.

## The read

1. `json_read` resets the reader, and reads one value.
2. `json_read_value` skips the white space, and chooses the reader of the value by its first byte.
3. After the value, only white space can come. Thus `{} x` is no JSON.

The white space of JSON is the space, the tab, the line feed and the carriage return.

## Functions

| Function | Result |
| --- | --- |
| `json_skip_space(r)` | Moves `at` past the white space. |
| `json_take(r, kind)` | Gives the index of a new token at `at`, or -1 when the room is full, and then sets `full`. |
| `read_word(r, word, kind)` | Reads `true`, `false` or `null`. Gives -1 for other bytes. |
| `json_read_value(r)` | Reads one value. Gives 0, or -1. |
| `json_read(r)` | Reads the whole text. Gives 0 when it is one value of JSON, else -1. |
