# src/inspector/query/query_compile.c

This file reads the list of the terms of a query.

## The list

```pseudo
FUNCTION compile(text : STRING) RETURNS INTEGER
   failed <- read_term()
   WHILE NOT failed AND (skip() = ',' OR is_join())
      IF skip() = ',' THEN
         at <- at + 1
         failed <- read_term()
      ELSE
         failed <- join()
      ENDIF
   ENDWHILE
   IF failed THEN
      RETURN 1
   ENDIF
   IF skip() <> end THEN
      RETURN fail_after()
   ENDIF
   RETURN 0
ENDFUNCTION
```

A term reads only its own characters. Thus a character after it that is no comma and no `||` ends the list, and the call refuses it.

## Functions

| Function | Result |
| --- | --- |
| `query_skip(r)` | Moves past the spaces and the tabs. Gives the next character, or 0 at the end. |
| `query_fault(r, at)` | Sets the column of the fault to `at + 1`, and gives the fault, for its text. |
| `read_terms(r)` | Reads the terms with a comma or `||` between them. Gives true for a fault. |
| `fail_after(r)` | Writes the fault of a character after a term. Gives 1. |
| `inspector_compile(text, q)` | Gives 0 for a query, or 1 with the fault. |
