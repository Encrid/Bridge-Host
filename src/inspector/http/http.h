/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef HTTP_H
    #define HTTP_H

    #include "bridge_host_inspector.h"

constexpr size_t HTTP_DIGITS_MOST = 18;

bool http_has_word(const char *bytes, size_t len, const char *word);

size_t http_find(const char *head, size_t len, size_t from, const char *word);

int http_read_length(const char *head, size_t len, size_t *length);

bool http_is_foreign(const char *head, size_t len);

#endif
