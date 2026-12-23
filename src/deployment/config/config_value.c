/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "config.h"

static_assert(BRIDGE_LEVEL_MOST == 7);

static const manifest_rule_t RULES[] = {
    [CHECK_ARRIVE - CHECK_ARRIVE] = { MANIFEST_ALLOW_WORD, 0, 0,
        "ask load leave ", "\"ask\", \"load\" or \"leave\"" },
    [CHECK_ROUNDS - CHECK_ARRIVE] = { MANIFEST_ALLOW_WHOLE, 0, UINT32_MAX, "",
        "a whole number, from 0 to 4294967295" },
    [CHECK_PAIRS - CHECK_ARRIVE] = { MANIFEST_ALLOW_PAIRS, 0, 0, "",
        "a list of pairs of systems" },
    [CHECK_SIZE - CHECK_ARRIVE] = { MANIFEST_ALLOW_WHOLE, 1, INT64_MAX, "",
        "a whole number, from 1" },
    [CHECK_VALUE - CHECK_ARRIVE] = { MANIFEST_ALLOW_FLAG
        | MANIFEST_ALLOW_WHOLE | MANIFEST_ALLOW_REAL | MANIFEST_ALLOW_TEXT
        | MANIFEST_ALLOW_EMPTY, INT64_MIN, INT64_MAX, "",
        "text, a number, true or false" },
    [CHECK_RECORD - CHECK_ARRIVE] = { MANIFEST_ALLOW_WHOLE, 0,
        BRIDGE_LEVEL_MOST, "", "a level, from 0 to 7" },
    [CHECK_MODULE_PAIRS - CHECK_ARRIVE] = { MANIFEST_ALLOW_PAIRS, 0, 0, "",
        "a list of pairs of modules" },
    [CHECK_PORT - CHECK_ARRIVE] = { MANIFEST_ALLOW_WHOLE, 0, UINT16_MAX, "",
        "a port, from 0 to 65535" },
    [CHECK_ADDRESS - CHECK_ARRIVE] = { MANIFEST_ALLOW_TEXT, 0, 0, "",
        "an address of IPv4, such as \"127.0.0.1\"" },
    [CHECK_IDENTITY - CHECK_ARRIVE] = { MANIFEST_ALLOW_TEXT, 0, 0, "",
        "the identity of a module, with its version" },
    [CHECK_GAP - CHECK_ARRIVE] = { MANIFEST_ALLOW_WHOLE | MANIFEST_ALLOW_WORD,
        1, INT32_MAX, "none ", "a whole number of milliseconds, from 1 to "
        "2147483647, or \"none\"" }
};

int64_t config_read_address(const char *text)
{
    int64_t address = 0;
    uint32_t part = 0;
    uint32_t digits = 0;
    uint32_t at = 0;

    for (const char *c = text;; c++) {
        if (*c >= '0' && *c <= '9' && digits < 3) {
            part = part * 10 + (uint32_t)(*c - '0');
            digits++;
            continue;
        }
        if (!digits || part > 255 || at == 4 || (*c && *c != '.'))
            return (-1);
        address |= (int64_t)part << (8 * at++);
        if (!*c)
            return (at == 4 ? address : -1);
        part = 0;
        digits = 0;
    }
}

const char *config_check_value(const value_t *v, enum check check)
{
    if (check == CHECK_ADDRESS && (v->kind != MANIFEST_TEXT
        || config_read_address(v->text) < 0))
        return (RULES[CHECK_ADDRESS - CHECK_ARRIVE].why);
    if (check == CHECK_IDENTITY && (v->kind != MANIFEST_TEXT
        || !strchr(v->text, ':') || !strchr(v->text, '@')))
        return (RULES[CHECK_IDENTITY - CHECK_ARRIVE].why);
    if (check < CHECK_ARRIVE)
        return (manifest_check_value(v,
            manifest_get_rule((enum manifest_check)check)));
    return (manifest_check_value(v, &RULES[check - CHECK_ARRIVE]));
}
