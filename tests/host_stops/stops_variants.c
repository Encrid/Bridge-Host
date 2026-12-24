/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "stops_rules.h"

static const stops_variant_t VARIANTS[STOPS_VARIANTS] = {
    { "stops:a@1", "calm", "stops_a1calm", 0, 0 },
    { "stops:a@2", "calm", "stops_a2calm", 0, 0 },
    { "stops:ab@1", "calm", "stops_b1calm", 1, 0 },
    { "stops:ab@2", "calm", "stops_b2calm", 1, 0 },
    { "stops:a@1", "gives", "stops_a1gives", 0, 0 },
    { "stops:a@1", "hears", "stops_a1hears", 0, 0 },
    { "stops:a@1", "both", "stops_a1both", 0, 0 },
    { "stops:a@2", "both", "stops_a2both", 0, 0 },
    { "stops:a@1", "breaks", "stops_a1breaks", 0, 0 },
    { "stops:ab@1", "gives", "stops_b1gives", 1, 0 },
    { "stops:ab@1", "hears", "stops_b1hears", 1, 0 }
};

const stops_variant_t *stops_variant(uint32_t at)
{
    return (&VARIANTS[at]);
}

uint32_t stops_name_of(const char *identity)
{
    return (!strncmp(identity, "stops:ab@", 9));
}

static bool read_module(uint32_t at)
{
    stops_t *g = stops_get();
    char path[STOPS_PATH] = "";
    os_folder_t *in = os_folder_open(g->args[4]);
    char *bytes = nullptr;

    snprintf(path, sizeof(path), "%s%s", VARIANTS[at].file, LIBRARY_SUFFIX);
    if (!in)
        return (false);
    bytes = os_folder_read_file(in, path, &g->lens[at]);
    if (bytes)
        g->bytes[at] = malloc(g->lens[at] + 1);
    if (g->bytes[at])
        memcpy(g->bytes[at], bytes, g->lens[at]);
    os_folder_close(in);
    return (g->bytes[at] != nullptr);
}

bool stops_read_modules(void)
{
    for (uint32_t i = 0; i < STOPS_VARIANTS; i++)
        if (!read_module(i))
            return (printf("no module %s\n", VARIANTS[i].file), false);
    return (true);
}
