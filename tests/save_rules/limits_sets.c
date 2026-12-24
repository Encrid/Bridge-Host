/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "limits.h"
#include "rules_save.h"
#include "save.h"

static size_t put_more(uint8_t *bytes, size_t len, uint32_t more)
{
    const bridge_buffer_t *b = &limit_get()->set[0];
    const uint32_t count = 1 + more;
    const uint32_t one = (uint32_t)b->len;
    const size_t step = sizeof(one) + b->len;
    size_t at = SAVE_HEAD;

    memcpy(bytes + at, &count, sizeof(count));
    at += sizeof(count) + step;
    memmove(bytes + at + more * step, bytes + at, len - at);
    for (uint32_t i = 0; i < more; i++, at += step) {
        memcpy(bytes + at, &one, sizeof(one));
        memcpy(bytes + at + sizeof(one), b->at, b->len);
    }
    limit_seal(bytes, len + more * step);
    return (len + more * step);
}

static bool are_taken(uint32_t count, bool *loads)
{
    static uint8_t bytes[LIMIT_FILE];
    static bridge_buffer_t sets[LIMIT_SETS];
    limit_t *l = limit_get();
    const save_source_t s = limit_get_source();
    const size_t len = save_write(&s, bytes, sizeof(bytes));

    *loads = limit_loads(bytes, put_more(bytes, len, count - 1));
    for (uint32_t i = 0; i < count; i++)
        sets[i] = l->set[0];
    l->type = (save_type_t){ sets, count, 0 };
    return (limit_is_taken());
}

const char *seed_sets(uint64_t x, bool mutant)
{
    const bool many = rule_reach()->index % 2;
    const uint32_t off = (uint32_t)(rule_next(&x) % (many ? LIMIT_SETS
        - LIMIT_SET : LIMIT_SET));
    bool loads = false;
    bool taken = false;

    limit_clear(1);
    limit_get()->types[0].size = 4;
    limit_add(0, BRIDGE_FIELD_UINT8, 0, 0);
    limit_describe(1);
    taken = are_taken(many ? LIMIT_SET + 1 + off : LIMIT_SET - off, &loads);
    rule_reach()->counts[many]++;
    if (taken != (!many != mutant) || loads != taken)
        return ("a type is not refused for its many descriptions");
    return (nullptr);
}
