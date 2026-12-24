# src/inspector/http/http_browser.c

This file tells a request of a web page from a request of a tool.

A page on any site can make the browser of the user send a request to the inspector. Such a `POST` always has a header `Origin`.
The owner of a site can also point its name at `127.0.0.1`. Then the header `Host` holds that name, and not an address.

The test program `inspector-serve-rules-cut` holds the same 2 functions with no check, in place of this file.

## Functions

| Function | Result |
| --- | --- |
| `read_byte(text, len, byte)` | Reads a whole number of at most 3 digits. Gives its length, or 0 for a number past 255. |
| `is_address(text, len, address)` | Tells if the text is an IPv4 address of the loopback, or `address`. When `address` is 4 zeros, it takes any one. |
| `is_host(text, address)` | Tells if a value of `Host` is `localhost` or a right address. It skips the spaces and a port. |
| `inspector_http_is_host(head, len, address)` | Tells if each header `Host` of the head has a right value. A head with no `Host` is right. |
| `http_is_foreign(head, len)` | Tells if the head has a header `Origin`. |
