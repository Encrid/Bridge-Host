/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "reads.h"

static const char ARENA[] = "heroab";
static const int32_t SCORES[] = { 40, -3, 8 };
static const int32_t WORLD[] = { 77 };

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

int fake_read_text(void *ud, uint32_t at, uint32_t len, const char **bytes)
{
    if (((fake_t *)ud)->fault == FAKE_TEXT)
        return (-1);
    if ((uint64_t)at + len > sizeof(ARENA) - 1)
        return (0);
    *bytes = ARENA + at;
    return (1);
}
