# src/inspector/json/json_number.c

This file reads a number by the grammar of JSON: an optional minus, an integer part, an optional fraction, and an optional exponent.
The integer part is `0`, or a digit from 1 then digits. Thus `01`, `1.`, `1e` and `-` are refused.
The reader does not convert the number. `json_get_uint` converts a whole number later.

## Functions

| Function | Result |
| --- | --- |
| `count_digits(r, at)` | Gives the count of the digits from `at`. |
| `read_fraction(r, at)` | Moves `*at` past a dot and its digits. Gives false for a dot with no digit. |
| `read_exponent(r, at)` | Moves `*at` past an `e` or `E`, a sign, and the digits. Gives false with no digit. |
| `json_read_number(r)` | Writes the token of the number. Gives 0, or -1. |
