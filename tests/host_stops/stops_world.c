/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops_rules.h"

static void take_record(void *, const bridge_record_t *r)
{
    static const char STOPPED[] = "the world has stopped: module '";
    stops_t *g = stops_get();
    char text[512] = "";
    const char *at = nullptr;

    snprintf(text, sizeof(text), "%.*s", (int)r->len, r->text);
    at = strstr(text, STOPPED);
    if (at)
        g->stopper = stops_name_of(at + sizeof(STOPPED) - 1);
    if (strstr(text, "the world runs again"))
        g->stopper = STOPS_NONE;
}

bool stops_open(void)
{
    const deploy_bridge_t bridge = stops_bridge();
    stops_t *g = stops_get();

    if (!stops_make_place())
        return (false);
    stops_check_local();
    stops_check_program();
    g->d = deploy_open(g->deployment, g->copies);
    if (g->d)
        g->h.w = bridge_create(&g->d->world, take_record, nullptr);
    if (g->h.w)
        g->c = deploy_content_open(g->d, &bridge);
    return (g->c && !deploy_content_look(g->c, DEPLOY_LOOK_FIRST));
}

void stops_close(void)
{
    stops_t *g = stops_get();

    if (g->c)
        deploy_content_unload(g->c);
    deploy_content_close(g->c);
    if (g->h.w)
        (void)bridge_destroy(g->h.w);
    deploy_close(g->d);
    g->c = nullptr;
    g->h.w = nullptr;
    g->d = nullptr;
    stops_remove_place();
}

uint32_t stops_get_running(uint32_t name)
{
    bridge_system_row_t rows[32] = {};
    const int count = bridge_list_systems(stops_get()->h.w, rows, 32);
    const stops_variant_t *v = nullptr;

    for (int i = 0; i < count; i++)
        for (uint32_t at = 0; at < STOPS_VARIANTS; at++) {
            v = stops_variant(at);
            if (v->name == name && !strcmp(v->build, rows[i].name)
                && !strcmp(v->identity, rows[i].identity))
                return (at);
        }
    return (STOPS_NONE);
}

void stops_drop_modules(void)
{
    stops_t *g = stops_get();

    for (uint32_t i = 0; i < STOPS_VARIANTS; i++) {
        free(g->bytes[i]);
        g->bytes[i] = nullptr;
    }
}
