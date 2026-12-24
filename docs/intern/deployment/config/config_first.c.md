# src/deployment/config/config_first.c

This file finds the statements of a key that are over all the others.

`config_find_first` reads the local file first, since it overrides the rest. Then it reads the deployment.
`find_in` keeps the statement of a file. When the file states nothing, it goes to the files that it names, in their order.

It reads each file 1 time for a search. Without that, 30 levels of 2 files that name the same 2 files would take 2^30 reads.
A file that was read before adds nothing: its statement is kept, or the files that it names were read.

## Functions

| Function | Result |
| --- | --- |
| `config_find_first` | Puts the statements into `first`, in the order of the files, and their number into `count`. |
