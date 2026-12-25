/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "world_fake.h"

static const char ARENA[] = "say \"hi\"\n";
static const uint32_t TEXTS[3][2][2] = { { { 0, 9 }, { 2, 1 } },
    { { 4, 2 }, { 0, 0 } }, { { 0, 0 }, { 0, 0 } } };
static const uint32_t ZONE_COUNTS[] = { 3, 1, 2 };
static const uint32_t ZONE_ROOMS[] = { 4, 1, 2 };
static const int32_t SCORES[] = { 40, -3 };
static const int32_t WORLD[] = { 77 };

int fake_count_types(void *ud)
{
    int fault = *(int *)ud;

    if (fault == FAKE_COUNT)
        return (-1);
    return (fault == FAKE_COUNT_MORE ? (int)FAKE_TYPES + 1 : (int)FAKE_TYPES);
}

int fake_read_cells(void *ud, uint32_t type, bridge_cell_t *out, int max)
{
    const bridge_cell_t scores[] = { { 9, &SCORES[0] }, { 12, &SCORES[1] } };
    const bridge_cell_t world[] = { { 0, WORLD } };
    int fault = *(int *)ud;
    int n = type == 6 ? 2 : 1;

    if (fault == FAKE_CELLS || (type != 6 && type != 8))
        return (-1);
    n = n < max ? n : max;
    memcpy(out, type == 6 ? scores : world, (size_t)n * sizeof(*out));
    return (fault == FAKE_CELLS_MANY ? max + 1 : n);
}

int64_t fake_read_list(void *ud, bridge_list_ref_t ref, const void **items,
    uint32_t *room)
{
    static const uint16_t steps[] = { 3, 4, 5 };
    static const float spots[] = { 1.0F, 2.0F };
    const void *zones[] = { steps, spots, "zz" };
    uint64_t row = ref.id == 5 ? 0 : ref.id - 6;
    uint32_t k = ref.field == 64;
    int fault = *(int *)ud;

    if (ref.type == 9 && fault != FAKE_LIST) {
        *items = zones[ref.field / 12];
        if (room)
            *room = ref.id == 5 ? ZONE_ROOMS[ref.field / 12] : 1 + !ref.field;
        return (ref.id == 5 ? ZONE_COUNTS[ref.field / 12] : 0);
    }
    if (ref.type || fault == FAKE_TEXT)
        return (-1);
    *items = ARENA + TEXTS[row][k][0];
    return (TEXTS[row][k][1]);
}

int world_test_run(int count, char **words)
{
    static char text[RPC_TEXT_MOST];
    int fault = count < 6 ? 0 : atoi(words[2]);
    inspector_source_t source = rpc_get_source(&fault, "full");
    inspector_config_t c = {};
    inspector_t *in = nullptr;
    const char *out = nullptr;
    size_t n = 0;

    if (count < 6 || strcmp(words[1], "world"))
        return (watch_rule_run(count, words));
    c = (inspector_config_t){ &source, 256, (uint32_t)atoi(words[3]), 2,
        RPC_TEXT_MOST, RPC_TEXT_MOST, (uint32_t)atoi(words[4]),
        fault == FAKE_READ_ONLY ? nullptr : "game:tools@1.0.0" };
    fake_add_world(&source);
    in = inspector_open(&c, text);
    rpc_join(text, count, words, 5);
    n = inspector_answer(in, text, strlen(text), &out);
    printf("answer: %.*s\n", (int)n, out);
    inspector_close(in);
    return (0);
}
