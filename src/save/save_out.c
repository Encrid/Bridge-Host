/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "save.h"

static void put_head(const save_plan_t *p, save_out_t *out, uint64_t total)
{
    uint32_t zero = 0;

    save_put(out, SAVE_MAGIC, sizeof(SAVE_MAGIC));
    save_put_u32(out, SAVE_VERSION);
    save_put_u32(out, zero);
    save_put_u32(out, p->types);
    save_put_u32(out, p->id_count);
    save_put(out, &total, sizeof(total));
}

static void put_type(const save_type_t *type, save_out_t *out)
{
    const bridge_buffer_t *b = type->described;

    save_put_u32(out, type->described_count);
    for (uint32_t i = 0; i < type->described_count; i++, b++) {
        save_put_u32(out, (uint32_t)b->len);
        save_put(out, b->at, b->len);
    }
}

static void put_body(const save_plan_t *p, save_out_t *out)
{
    const save_source_t *s = p->s;

    for (uint32_t i = 0; i < p->types; i++)
        put_type(s->get_type(s->ud, p->order[i]), out);
    save_put(out, p->ids, (size_t)p->id_count * sizeof(*p->ids));
    for (uint32_t i = 0; i < p->types; i++)
        save_put_column(p, p->order[i], out);
}

size_t save_put_all(const save_plan_t *p, save_out_t *out)
{
    save_out_t count = { nullptr, 0 };
    uint64_t hash;

    put_head(p, &count, 0);
    put_body(p, &count);
    count.at += SAVE_HASH;
    if (!out->bytes)
        return (count.at);
    put_head(p, out, count.at);
    put_body(p, out);
    hash = save_hash(out->bytes, out->at);
    save_put(out, &hash, sizeof(hash));
    return (out->at);
}
