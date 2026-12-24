# src/deployment/toml/toml_measure.c

This file measures a text before `toml_read_text` takes its block.

The length goes from the first quote to the last one, or to the end of the line for a text with no end.
In a text with `"`, the byte after a `\` is passed over, so an escaped quote does not end it.
Each escape gives at most as many bytes as it has, so the block is large enough.
A block of the rest of the line for each text would grow with the square of a list on 1 line.

## Functions

| Function | Result |
| --- | --- |
| `toml_measure_text` | The bytes of a text with its first quote, and with no last quote. |
