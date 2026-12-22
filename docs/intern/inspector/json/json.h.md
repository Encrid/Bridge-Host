# src/inspector/json/json.h

This header gives the reader and the writer of JSON of the inspector.

## The tokens

The reader turns a text into a flat array of tokens, in the order of the text. Each object and each array comes before its members.
An object holds a key token, then the tokens of its value, for each member.

| Field of `json_token_t` | Content |
| --- | --- |
| `start` | The place of the first byte. For a string, the byte after its quote. |
| `len` | The bytes of the token. For a string, the bytes between its quotes, with each escape as written. |
| `size` | The members of an object, or the items of an array. |
| `next` | The index of the first token after this token and each token inside it. |
| `kind` | A value of `enum json_kind`. |
| `pad` | Unused. |

| Field of `json_reader_t` | Content |
| --- | --- |
| `text`, `len` | The text and its bytes. |
| `tokens`, `most` | The room for the tokens and its size. |
| `at` | Where the reader is in the text. |
| `count` | The tokens that the reader wrote. |
| `depth` | The objects and the arrays that the reader is in. At most `JSON_DEPTH_MOST`, 32. |
| `full` | True after a token that the room of the tokens did not hold. |
| `pad` | Unused. |

| Field of `json_writer_t` | Content |
| --- | --- |
| `out`, `cap` | The room of the caller and its size. |
| `len` | The bytes written. |
| `full` | True after a write that did not fit. Then each later write does nothing. |
| `pad` | Unused. |
