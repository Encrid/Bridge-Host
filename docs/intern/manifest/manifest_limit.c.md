# src/manifest/manifest_limit.c

This file holds the limit of the bytes that `parse` reads.

A module comes from another author, and some steps take a time that grows with the square of its words.
One is the search for a double name in `settings`, and another is the search for a default of each setting.
With 65536 bytes, such a step takes about 1 second at most. With some megabytes, it can take many minutes.
The size of the rest of the file does not count: `docs/intern/manifest/manifest_search.c.md`.
The bytes of the section after the last word do not count, since a linker can fill them.

## Functions

| Function | Result |
| --- | --- |
| `manifest_fits` | Tells if the words up to this number of bytes are allowed. |
