# src/manifest/manifest_inside.h

This private header is shared by the sources of the library.

- `format_t` pairs a magic head with the function that locates the section of the manifest.
- `key_rule_t` gives a key of a module: its name and its check. Its width, its offset and `none` place its value in `bridge_module_config_t`.
- `key_path_t` gives the path of a key: its names and their count.

## Functions

| Function | Result |
| --- | --- |
| `manifest_number` | Reads a little-endian number of a given width, with a bounds check. |
| `manifest_find_elf`, `manifest_find_macho`, `manifest_find_wasm` | Find the manifest section of one format. |
| `manifest_find` | Picks the format from the head and gives the backend name. |
| `manifest_fits` | Tells if the words of a manifest are within the limit. |
| `manifest_count` | Counts the words of one key in a text of words. |
| `manifest_sort` | The places of texts in their sorted order. |
| `manifest_drop_repeats` | Drops each name of a list that is there again. |
| `manifest_split` | Makes the sorted list of the words of a module. |
| `manifest_search` | Counts the words of one key in the manifest of a module, up to 2. |
| `manifest_take` | Takes the key, by its length, and the value of one `key=value` word into `manifest_t`. |
| `manifest_read_word` | Reads the identity or a later word, and gives the reason of a refused word. |
| `manifest_get_key` | The rule of a key, by its index. |
| `manifest_put` | Writes a value into the field of a key. |
| `manifest_keep_value` | Keeps a value in the `manifest_made_t`. |
| `manifest_tell` | Gives one `manifest_told_t` to `tell` of the host. |
| `manifest_find_own` | A default of the manifest, after its check. |
| `manifest_own_words` | Tells the missing words of the manifest and the value of each word. |
| `manifest_find_value` | The value of a key, from the host or from the manifest. |
| `manifest_is_setting_list` | Whether a value is a list of settings: `docs/intern/manifest/manifest_setting_list.c.md`. |
| `manifest_take_setting_list` | Takes a list setting: `docs/intern/manifest/manifest_setting_list.c.md`. |
| `manifest_take_list` | Takes a grant or the losses. |
| `manifest_take_phases` | Takes the phases. |
| `manifest_take_settings` | Takes the settings. |
