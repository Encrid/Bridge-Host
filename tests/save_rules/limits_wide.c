/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"
#include "rules_save.h"

void limit_draw_rows(uint64_t *x, bool wide)
{
    limit_t *l = limit_get();
    uint32_t sum = 0;

    limit_clear(1);
    l->types[0].size = 4;
    limit_describe(1);
    l->row_types = 2 + (uint32_t)(rule_next(x) % 3);
    for (uint32_t t = 1; t < l->row_types; t++) {
        l->rows[t] = wide ? LIMIT_SMALL + 1 + (uint32_t)(rule_next(x)
            % (1U << 30)) : (uint32_t)(rule_next(x) % 200);
        sum += l->rows[t];
    }
    l->rows[0] = (uint32_t)(rule_next(x) % 200) - (wide ? sum : 0);
}

const char *seed_rows(uint64_t x, bool mutant)
{
    bool wide;

    for (int i = 0; i < RULE_TRIALS; i++) {
        wide = !i || rule_next(&x) & 1;
        limit_draw_rows(&x, wide);
        rule_reach()->counts[wide]++;
        if (limit_is_taken() != (!wide != mutant))
            return (wide ? "a save of more than 4294967295 rows is taken"
                : "a save of few rows is refused");
    }
    return (nullptr);
}

static void draw_items(uint64_t *x, bool wide)
{
    limit_t *l = limit_get();

    limit_clear(2);
    l->types[1].size = 1 + (uint32_t)(rule_next(x) % 2);
    limit_add(1, BRIDGE_FIELD_UINT8, 0, 0);
    limit_add(0, BRIDGE_FIELD_LIST, 0, 1)->type = limit_name(1);
    l->types[0].size = 8 + l->types[1].size;
    l->item_count = wide ? 1025 + (uint32_t)(rule_next(x) % 400)
        : (uint32_t)(rule_next(x) % 100);
    limit_describe(2);
}

static size_t write_items(uint64_t *x, uint8_t *bytes, size_t room, bool wide)
{
    limit_t *l = limit_get();
    save_source_t s = limit_get_source();
    size_t len;

    draw_items(x, wide);
    len = save_write(&s, bytes, room);
    l->types[1].size = wide ? 1U << 22 : 1 + (uint32_t)(rule_next(x) % 999);
    l->types[0].size = 8 + l->types[1].size;
    limit_describe(2);
    return (len);
}

const char *seed_items(uint64_t x, bool mutant)
{
    static uint8_t bytes[2 * LIMIT_ITEMS];
    const limit_t *l = limit_get();
    save_target_t t = limit_get_target();
    save_result_t r = {};
    save_load_config_t c = { bytes, 0, nullptr, 0, SAVE_NEW_IDS };
    bool wide = rule_reach()->index % 2 == 0;

    c.len = write_items(&x, bytes, sizeof(bytes), wide);
    rule_reach()->counts[wide]++;
    if (save_load(&t, &c, &r) != (wide != mutant))
        return (wide ? "a value of more than 4294967295 bytes is taken"
            : "a value with few items is refused");
    if (wide && strcmp(r.why, "the items of a value pass 4294967295 bytes"))
        return ("a value of more than 4294967295 bytes gives another reason");
    return (wide || l->attached == l->item_count ? nullptr
        : "a value gets another count of items");
}
