/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_config.h"

size_t toml_measure_text(const char *text)
{
    size_t len = 1;

    if (rules_is_cut("rest"))
        return (strcspn(text, "\n") + 1);
    while (text[len] && text[len] != *text && text[len] != '\n')
        len += 1 + (*text == '"' && text[len] == '\\' && text[len + 1]);
    return (len);
}
