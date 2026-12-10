# src/deployment/config/config_file.c

This file loads one file from disk and adds it to the `config_t`.

`read_text` reads the whole file with `read_whole`. An empty file gives an empty text, and a file that does not open, or finds no memory, gives null.
`config_add_file` stores the path, the folder and the whole path, then parses the text with `toml_read`.
It prints `cannot read '<path>'` when the load fails, or no memory is left for the folder, or mosl gives no whole path.
It prints the reason of the reader when the parse fails.
A file with no folder is not taken, since `config_path` joins the folder of a file to each path that the file names.

`config_add_file` owns the path in each case. When the load or the parse fails, it frees the path and the parts of the file.
`take_text` parses the text, frees it, and prints the reason of a refusal.

Thus each file of the `config_t` has a whole path. The content walk and watch compare it to skip the folder `<file>.d` of the deployment.

`config_find_whole` looks a file up by its whole path. `config_say_chain` prints the files of a naming loop.

## Functions

| Function | Result |
| --- | --- |
| `config_add_file` | Adds a parsed file, or gives -1 on a load or parse error. |
| `config_find_whole` | Gives the index of a file with that whole path, or -1. |
| `config_say_chain` | Prints the chain of files from one file back to another. |
