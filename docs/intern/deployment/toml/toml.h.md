# src/deployment/toml/toml.h

This header defines the values and statements of the TOML reader and declares its functions.
A `value_t` is the `manifest_value_t` of the library. Its kind tells whether it holds a flag, a whole number, a real number, a text, a list, or an empty table.
An `entry_t` is one statement: a key of several names, a line, and a value.
A `toml_t` owns the entries, and keeps the first reason with its line when the reader refuses.
A `reading_t` is the cursor: the text position, the current table, the level of the nesting, the most statements, and the output.

## The memory

A `toml_t` owns its entries. Each entry owns the array of its key, and its value.
The entries share the names of their keys: the names of a table are in each key under the table.
Thus a `toml_t` keeps each name one time, in `names`, and `toml_free` frees each name one time.
The cursor owns the array of the current table, and the reader frees it.

## Functions

| Function | Result |
| --- | --- |
| `toml_read` | Reads a whole text into a `toml_t`, up to a count of statements. |
| `toml_refuse`, `toml_skip` | Keep the first reason, and step over spaces and tabs. |
| `toml_read_pair`, `toml_read_inline`, `toml_read_key`, `toml_read_value`, `toml_read_text`, `toml_read_number` | Read one part of the grammar. |
| `toml_measure_text` | Measures a text up to its last quote. |
| `toml_is_full` | Tells if a text already gave the most statements. |
| `toml_go_in`, `toml_go_out` | Enter and leave a list or an inline table, up to `TOML_LEVELS`. |
| `toml_add`, `toml_has_prefix` | Add a statement, and test a key prefix. |
| `toml_is_same`, `toml_say` | Compare two values, and print one. |
| `toml_free` | Free a `toml_t` with its names and values. |
