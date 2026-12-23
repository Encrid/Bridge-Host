/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

#if defined(BH_TEST_CUT_BIT) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_BIT is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_BIT
constexpr bool SAVE_BIT_SET = false;
#else
constexpr bool SAVE_BIT_SET = true;
#endif

static bool carry_row(save_load_t *l, const save_type_in_t *t,
    uint32_t place)
{
    uint64_t id = place == SAVE_SINGLETON ? 0 : l->map[place];
    bridge_relay_t r = { t->type.described, t->type.described_count,
        t->size, l->old, { l->value, t->world_size }, {} };

    if (l->t->relay(l->t->ud, &r) < 0)
        return (false);
    save_remap(l, t);
    if (!save_put_lists(l, t)
        || !l->t->attach(l->t->ud, id, t->world,
            (save_bytes_t){ l->value, l->tail }))
        return (false);
    if (t->world_storage == BRIDGE_TOGGLE
        && SAVE_BIT_SET && !l->t->set_on(l->t->ud, id, t->world, l->on))
        return (false);
    l->r->values++;
    return (true);
}

static bool read_row(save_load_t *l, save_type_in_t *t, bool write)
{
    uint32_t place = save_get_u32(&l->in);
    const uint8_t *on = t->storage == BRIDGE_TOGGLE ? save_get(&l->in, 1)
        : nullptr;
    const uint8_t *value = nullptr;

    if (place != SAVE_SINGLETON && place >= l->entity_count)
        l->in.bad = true;
    if (on && *on > 1)
        l->in.bad = true;
    l->on = !on || *on;
    t->off += !l->on;
    write = write && t->world != SAVE_NONE;
    value = save_get(&l->in, t->size);
    if (value && write)
        memcpy(l->old, value, t->size);
    save_read_lists(l, t, write);
    if (l->in.bad || !write)
        return (!l->in.bad);
    return (carry_row(l, t, place));
}

static bool read_column(save_load_t *l, save_type_in_t *t, bool write)
{
    uint32_t rows = save_get_u32(&l->in);
    bool good = !l->in.bad;
    bool deep = false;

    t->rows = rows;
    t->off = 0;
    save_list_fields(&t->type, l->texts, &deep, SAVE_LISTS);
    t->ref_count = 0;
    if (write && t->world != SAVE_NONE) {
        save_take_refs(l, t);
        save_take_heads(l, t);
        good = good && (!rows || save_map_heads(l, t));
    }
    for (uint32_t r = 0; r < rows && good; r++)
        good = read_row(l, t, write);
    return (good);
}

int save_walk(save_load_t *l, bool write)
{
    bool good = true;

    l->in.at = l->columns_at;
    l->in.len -= SAVE_HASH;
    for (uint32_t i = 0; i < l->type_count && good; i++)
        good = read_column(l, &l->types[i], write);
    l->in.len += SAVE_HASH;
    if (write && !good)
        return (save_fail(l, l->short_of ? "no memory"
            : "the target refused a value"));
    if (!good || l->in.at != l->in.len - SAVE_HASH)
        return (save_fail(l, "the columns of the save do not fit its bytes"));
    return (0);
}
