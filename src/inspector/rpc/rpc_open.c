/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>

#include "rpc.h"

static_assert(sizeof(bridge_module_usage_row_t) >= sizeof(bridge_table_row_t));
static_assert(sizeof(bridge_module_usage_row_t) >= sizeof(bridge_cell_t));
static_assert(sizeof(bridge_module_usage_row_t) >= sizeof(bridge_changed_t));
static_assert(sizeof(bridge_module_usage_row_t)
    >= sizeof(bridge_system_row_t));

static bool check_config(const inspector_config_t *c, char *why)
{
    if (!c->source) {
        snprintf(why, INSPECTOR_WHY_MOST, "source is null");
        return (false);
    }
    if (c->tokens < RPC_TOKENS_LEAST) {
        snprintf(why, INSPECTOR_WHY_MOST, "tokens is %u: from %u", c->tokens,
            RPC_TOKENS_LEAST);
        return (false);
    }
    if (!c->rows)
        snprintf(why, INSPECTOR_WHY_MOST, "rows is 0: from 1");
    return (c->rows != 0);
}

static bool take_memory(inspector_t *in, const inspector_config_t *c)
{
    in->source = *c->source;
    in->identity = c->identity;
    in->tokens_most = c->tokens;
    in->rows_most = c->rows;
    in->page = c->page ? c->page : RPC_PAGE_DEFAULT;
    in->bytes = c->bytes ? c->bytes : RPC_BYTES_DEFAULT;
    in->room = c->room ? c->room : RPC_ROOM_DEFAULT;
    in->describe = (c->describe ? c->describe : RPC_DESCRIBE_DEFAULT) & ~7U;
    in->describe_most = in->describe;
    in->tokens = calloc(c->tokens, sizeof(*in->tokens));
    in->rows = calloc(c->rows, sizeof(bridge_module_usage_row_t));
    in->places = calloc(c->rows, sizeof(*in->places));
    in->described = malloc((size_t)in->describe + in->room);
    return (in->tokens && in->rows && in->places && in->described);
}

inspector_t *inspector_open(const inspector_config_t *c, char *why)
{
    inspector_t *in = nullptr;

    if (!check_config(c, why))
        return (nullptr);
    in = calloc(1, sizeof(*in));
    if (in && take_memory(in, c))
        return (in);
    snprintf(why, INSPECTOR_WHY_MOST, "no memory");
    inspector_close(in);
    return (nullptr);
}

void inspector_close(inspector_t *in)
{
    if (!in)
        return;
    free(in->tokens);
    free(in->rows);
    free(in->places);
    free(in->described);
    free(in);
}
