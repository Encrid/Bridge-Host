# src/inspector/http/http_read.c

This file reads the head of a request, and tells if its body is all there.

## The read

1. `find_head` looks for the blank line in the first `INSPECTOR_HEAD_MOST` bytes.
2. With no blank line, the read asks for more bytes, or refuses with 431 past the limit.
3. `check_line` checks the method, the path and the version, in this order.
4. A header `Origin` refuses the request with 403: `http_browser.c`.
5. The length must be there, and at most `body_most`.
6. With fewer bytes than the head and the body, the read asks for more.

## Functions

| Function | Result |
| --- | --- |
| `find_head(bytes, len)` | Gives the place after the blank line, or 0. |
| `refuse(h, status)` | Sets the status, and gives -1. |
| `has_text(bytes, len, text)` | Tells if the bytes start with `text`, case-sensitive. |
| `check_line(bytes, head, h)` | Gives 0 for `POST / HTTP/1.`, else -1 with 405, 404 or 400. |
| `inspector_http_read(bytes, len, body_most, h)` | Gives 0, `INSPECTOR_HTTP_MORE`, or -1. |
