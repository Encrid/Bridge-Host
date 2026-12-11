# src/inspector/http/http_length.c

This file finds the header `Content-Length`, and reads its value.

## The length

1. `http_read_length` looks at the start of each line after the request line.
2. The name of the header matches in any case, with its colon.
3. Spaces can come before and after the digits. Then the line ends.

## Functions

| Function | Result |
| --- | --- |
| `to_lower(c)` | Gives the lower case of an ASCII letter, and each other byte as it is. The `tolower` of glibc is a macro, whose conditions the count of the branches cannot measure. |
| `http_has_word(bytes, len, word)` | Tells if the bytes start with `word`, in any case. `word` is in lower case. |
| `read_digits(at, len, length)` | Reads the value of the header. Gives 0, or -1 with no digit, more than 18 digits, or other bytes before the line end. |
| `http_read_length(head, len, length)` | Gives 0 with the length of the first header `Content-Length`, or -1. |
