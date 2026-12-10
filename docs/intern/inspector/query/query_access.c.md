# src/inspector/query/query_access.c

This file reads the access of a term, between `[` and `]`.

## The words

`WORDS` and `ACCESS` give each word and its access, in the same order: `in` reads, `out` and `inout` write.
The word is each character up to the `]`, with no space taken away. Thus `[ in ]` is refused.
The column of each fault is the `[`.

## Functions

| Function | Result |
| --- | --- |
| `find_access(word, len)` | Gives the place of the word in `WORDS`, or `WORD_COUNT`. |
| `fail_access(r, len, closed)` | Writes the fault of a word that is not known, or of no `]`. Gives true. |
| `query_read_access(r, term)` | Reads the access into `access`. Gives true for a fault. |
