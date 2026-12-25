# src/net/replica/server_rows.c

This file reads the rows of one table into the spots.

## The columns

A column must have the stride of its layout, and a row for each row of the table. A column with bits is a toggle, which has no value to send: it is refused.

## Functions

| Function | Result |
| --- | --- |
| `check_column(s, t, k, r)` | Refuses a toggle, another stride, or fewer rows than the table. |
| `holds_all(s, t, r)` | Gives 1 when the table holds each type, 0 when it lacks one, or `NET_REFUSED`. |
| `copy_row(s, r, row, record)` | Copies the values of a row into the record, and tells whether one differed. |
| `take_row(s, r, id, row)` | Refuses an id outside the range. Else it copies a new or changed row, and marks it seen. |
| `server_rows(s, t, changed, why)` | Takes each row of a table that holds each type. It reads no column of a table with 0 rows, since the empty column of a kept table can give bits. |
