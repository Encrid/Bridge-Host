/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "toml.h"

size_t toml_measure_text(const char *text)
{
    const char quote = *text;
    size_t len = 1;

    while (text[len] && text[len] != quote && text[len] != '\n')
        len += 1 + (quote == '"' && text[len] == '\\' && text[len + 1]);
    return (len);
}
