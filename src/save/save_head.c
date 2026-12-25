/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "save.h"

#if defined(BH_TEST_CUT_HASH) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_HASH is for the test build of Bridge-Host only
#endif
#ifdef BH_TEST_CUT_HASH
constexpr bool SAVE_HASH_CHECKED = false;
#else
constexpr bool SAVE_HASH_CHECKED = true;
#endif

static int check_hash(save_load_t *l)
{
    const save_in_t *in = &l->in;
    uint64_t hash = 0;

    if (in->len < SAVE_HEAD + SAVE_HASH)
        return (save_fail(l, "the save has %zu bytes, fewer than its head",
            in->len));
    memcpy(&hash, in->bytes + in->len - SAVE_HASH, SAVE_HASH);
    if (SAVE_HASH_CHECKED
        && hash != save_hash(in->bytes, in->len - SAVE_HASH))
        return (save_fail(l, "the hash of the save differs: it is damaged"));
    return (0);
}

int save_read_head(save_load_t *l)
{
    save_in_t *in = &l->in;
    uint64_t stated = 0;
    uint32_t version;

    if (check_hash(l))
        return (1);
    if (memcmp(save_get(in, sizeof(SAVE_MAGIC)), SAVE_MAGIC, 8))
        return (save_fail(l, "not a save: its magic differs"));
    version = save_get_u32(in);
    if (version != SAVE_VERSION)
        return (save_fail(l, "version %u: this load knows %u", version,
            SAVE_VERSION));
    save_get_u32(in);
    l->type_count = save_get_u32(in);
    l->entity_count = save_get_u32(in);
    memcpy(&stated, save_get(in, sizeof(stated)), sizeof(stated));
    if (stated != in->len)
        return (save_fail(l, "the save states %llu bytes, and has %zu",
            (unsigned long long)stated, in->len));
    return (0);
}
