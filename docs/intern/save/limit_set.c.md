# src/save/limit_set.c

This file limits how many descriptions a type can have.

For each row, the relay of Bridge reads the whole set of the saved type again. A small forged file can state thousands of descriptions, and also thousands of rows.
With at most `SAVE_SET_MOST` descriptions, the time of a load grows with the rows, and not with the square of the file.

## Functions

| Function | Result |
| --- | --- |
| `save_is_set(count)` | Tells if a type can have this count of descriptions: 1 or more, up to the limit. |
