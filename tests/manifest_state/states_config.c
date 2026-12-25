/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "states.h"

void states_put_numbers(states_log_t *log, const int64_t *n)
{
    for (uint32_t i = 0; i < STATES_NUMBERS; i++)
        states_put(log, "%lld ", (long long)n[i]);
    states_put(log, "\n");
}

void states_put_names(states_log_t *log, const char *const *names,
    int64_t count)
{
    states_put(log, "names %lld", (long long)count);
    for (int64_t i = 0; i < count; i++)
        states_put(log, " '%s'", names[i]);
    states_put(log, "\n");
}

static void put_one(states_log_t *log, enum bridge_setting_kind kind,
    const bridge_value_t *v)
{
    states_put(log, " %d", kind);
    if (kind == BRIDGE_INT)
        states_put(log, " %lld", (long long)v->i);
    if (kind == BRIDGE_FLOAT)
        states_put(log, " %a", v->f);
    if (kind == BRIDGE_BOOL)
        states_put(log, " %d", v->b);
    if (kind == BRIDGE_STRING)
        states_put(log, " '%s'", v->s);
}

static void put_setting(states_log_t *log, const bridge_setting_t *s)
{
    states_put(log, "setting %s", s->key);
    put_one(log, s->kind, &s->v);
    for (uint32_t i = 0; s->kind == BRIDGE_LIST && i < s->v.l->count; i++)
        put_one(log, s->v.l->item, &s->v.l->items[i]);
    states_put(log, "\n");
}

void states_put_config(states_log_t *log, const bridge_module_config_t *cfg)
{
    const int64_t n[STATES_NUMBERS] = { cfg->hot_reload, cfg->on_error,
        cfg->element_limit, cfg->max_system_failures, cfg->work_limit,
        cfg->memory_limit, cfg->init_timeout, cfg->reload_timeout,
        cfg->shutdown_timeout, cfg->log_level, cfg->split, cfg->scratch,
        cfg->log_ring, cfg->spans, cfg->spawns, cfg->persistent,
        cfg->changes };

    states_put(log, "%s %u '%s' %d %d\n", cfg->identity, cfg->abi,
        cfg->config, cfg->pinned, cfg->reloadable);
    states_put_numbers(log, n);
    states_put_names(log, cfg->losses, cfg->loss_count);
    states_put_names(log, cfg->read, cfg->read_count);
    states_put_names(log, cfg->write, cfg->write_count);
    for (uint32_t i = 0; i < cfg->phase_count; i++)
        states_put(log, "phase %s '%s'\n", cfg->phases[i].from,
            cfg->phases[i].to);
    for (uint32_t i = 0; i < cfg->setting_count; i++)
        put_setting(log, &cfg->settings[i]);
}
