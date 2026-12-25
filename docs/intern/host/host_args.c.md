# src/host/host_args.c

This file gives the arguments of the program in UTF-8.

On Linux and macOS, `host_take_args` gives the arguments as they are.
On Windows, `argv` holds the arguments in the code page of the system, which has no place for most letters.
So `host_take_args` asks the C library for the arguments in UTF-16. It turns each into UTF-8.
It also gives their count again. The code page can turn a letter into a plain quotation mark, for example U+FF02, and then `argv` splits at other places.

The texts are in a buffer of the program. A line of Windows has at most 32767 characters, so it holds at most 16384 arguments, and 1 character gives at most 3 bytes.
If the C library has no memory for the arguments in UTF-16, `host_take_args` gives those of `argv`.

## Functions

| Function | Result |
| --- | --- |
| `host_take_args` | Gives the arguments in UTF-8, and sets their count. The next call writes over them. |
