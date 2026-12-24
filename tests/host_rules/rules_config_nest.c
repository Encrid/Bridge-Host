/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "rules_config.h"

static uint32_t draw_levels(uint64_t *s, uint32_t index)
{
    static const uint32_t FIRST[] = { RULES_LEVELS, RULES_LEVELS + 1,
        RULES_DEEP };

    if (index < sizeof(FIRST) / sizeof(*FIRST))
        return (FIRST[index]);
    return ((uint32_t)(rules_next(s) % (2 * RULES_LEVELS + 1)));
}

static uint32_t open_lists(uint64_t *s, char *text, uint32_t tables,
    uint32_t levels)
{
    static const char *const ITEMS[] = { "[", "[\n", "[1, ", "[ # [[\n" };
    uint32_t line = 1;
    uint32_t at = 1;
    uint32_t pick = 0;

    for (uint32_t i = tables; i < levels; i++) {
        at = i <= RULES_LEVELS ? line : at;
        pick = (uint32_t)(rules_next(s) % 4);
        text = strcpy(text, ITEMS[pick]) + strlen(ITEMS[pick]);
        line += pick % 2;
    }
    return (at);
}

void rules_make_nest(uint64_t *s, uint32_t index, rules_nest_t *n)
{
    char *end = n->text;

    n->levels = draw_levels(s, index);
    n->tables = (uint32_t)(rules_next(s) % (n->levels + 1));
    end += strlen(strcpy(end, "i = [[1], [[2], [3]]]\n"
        "j = {a={a=1}, b={a=1}}\nk = "));
    for (uint32_t i = 0; i < n->tables; i++)
        end = strcpy(end, "{a=") + 3;
    n->line = 2 + open_lists(s, end, n->tables, n->levels);
    end += strlen(end);
    *end++ = '1';
    memset(end, ']', n->levels - n->tables);
    end += n->levels - n->tables;
    memset(end, '}', n->tables);
    end[n->tables] = '\0';
}
