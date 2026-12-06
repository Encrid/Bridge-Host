# src/deployment/config/config_say.c

This file prints keys, places, and the reason that a key is refused.

`config_say_key` writes a dotted key as a part of a line, name by name, and quotes a name that is not bare.
It keeps no copy of the key, so a key has no limit of length.
`config_say_found` prints `not stated: <key>` when nothing states the key, or a clash between two peers.
It gets the key as its names, in a `keyed_t`, and writes it with `config_say_key`.
`config_say_where` writes the place of a value: its file and its line, or `its file` for a value of the manifest.
`config_say_over` prints each other file that also states the key.

## Functions

| Function | Result |
| --- | --- |
| `config_say_key` | Writes a dotted key, as a part of a line. |
| `config_say_found` | Gives true when exactly one value is found, else prints the problem. |
| `config_say_where` | Writes the place of a value, as a part of a line. |
| `config_say_over` | Prints the peer files that the chosen value overrides. |
