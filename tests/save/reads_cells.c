/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stddef.h>
#include <string.h>

#include "reads.h"

static const int32_t SCORES[] = { 40, -3, 8 };
static const int32_t WORLD[] = { 77 };
static const bridge_text_t TEXTS[2][3] = { { { 0, 4 }, { 4, 2 }, { 0, 0 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 } } };

int fake_count_types(void *ud)
{
    int fault = ((fake_t *)ud)->fault;

    if (fault == FAKE_COUNT)
        return (-1);
    return (fault == FAKE_LOOP ? (int)FAKE_TYPES : (int)FAKE_TYPES - 1);
}

static int count_cells(fake_t *f, uint32_t type)
{
    f->cells += type == 5;
    if (type == 7)
        return (1);
    if (f->cells > 1 && f->fault == FAKE_ROWS_MORE)
        return (3);
    return (f->cells > 1 && f->fault == FAKE_ROWS_FEWER ? 1 : 2);
}

int fake_read_cells(void *ud, uint32_t type, bridge_cell_t *out, int max)
{
    const bridge_cell_t cells[] = { { 9, &SCORES[0] }, { 12, &SCORES[1] },
        { 14, &SCORES[2] } };
    const bridge_cell_t world[] = { { 0, WORLD } };
    fake_t *f = ud;

    if (f->fault == FAKE_CELLS || (type != 5 && type != 7))
        return (-1);
    if (!out)
        return (count_cells(f, type));
    memcpy(out, type == 5 ? cells : world, (size_t)max * sizeof(*out));
    return (f->fault == FAKE_CELLS_CHANGE ? max + 1 : max);
}

int64_t fake_read_list(void *ud, bridge_list_ref_t ref, const void **items,
    uint32_t *)
{
    static const char arena[] = "heroab";
    uint32_t at = ref.field - (uint32_t)offsetof(fake_body_t, name);
    bridge_text_t text = {};

    if (((fake_t *)ud)->fault == FAKE_TEXT || ref.type
        || ref.field < offsetof(fake_body_t, name)
        || ref.field > offsetof(fake_body_t, tags[1]))
        return (-1);
    text = TEXTS[ref.id != 5][at / sizeof(text)];
    *items = arena + text.at;
    return (text.len);
}
