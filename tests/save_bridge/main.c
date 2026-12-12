/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "bridge.h"
#include "rows.h"

static bool save_from(bridge_save_t *b)
{
    bridge_world_t *w = bridge_save_open(b, b->from);
    char why[SAVE_WHY_MOST] = "";
    save_reads_t r = {};
    save_world_t *s = nullptr;
    save_source_t source = {};

    if (!w)
        return (false);
    r = bridge_save_reads(w);
    if (bridge_save_fill(w))
        s = save_world_open(&r, why);
    source = s ? save_world_source(s) : (save_source_t){};
    b->len = s ? save_write(&source, b->bytes, BRIDGE_SAVE_ROOM) : 0;
    printf("saved: %zu bytes\n", b->len);
    if (!s)
        printf("not saved: %s\n", why);
    save_world_close(s);
    (void)bridge_destroy(w);
    return (b->len > 0);
}

static int load_into(bridge_save_t *b)
{
    bridge_world_t *w = bridge_save_open(b, b->into);
    save_load_config_t c = {};
    const char *identity = b->grants ? BRIDGE_SAVE_SPY : BRIDGE_SAVE_OWNER;
    int refused = 1;

    if (!w)
        return (1);
    bridge_save_forge(b);
    c = (save_load_config_t){ b->bytes, b->len, b->losses, b->loss_count,
        b->ids };
    if (!b->grants || bridge_save_spy(b, w))
        refused = bridge_save_load(w, &c, identity);
    if (b->twice && !refused)
        refused = bridge_save_load(w, &c, identity);
    bridge_save_print(w);
    (void)bridge_destroy(w);
    return (refused);
}

static char **keep_base(char **argv)
{
    static char **base;

    if (argv)
        base = argv;
    return (base);
}

static int run(int count, char **words)
{
    static bridge_save_t b;
    char **base = keep_base(nullptr);

    if (count < 4)
        return (2);
    b = (bridge_save_t){ base[1], base[2], {}, {},
        (const char *const *)words + 4, (uint32_t)(count - 4),
        strncmp(words[3], "new", 3) ? SAVE_KEEP_IDS : SAVE_NEW_IDS, {}, {},
        {}, {}, 0, !strcmp(words[3], "twice"), 0, {} };
    b.grants = !strncmp(words[3], "newspy", 6) + !strcmp(words[3], "newspyall");
    snprintf(b.from, BRIDGE_SAVE_PATH, "%s/%s%s", base[3], words[1],
        LIBRARY_SUFFIX);
    snprintf(b.into, BRIDGE_SAVE_PATH, "%s/%s%s", base[3], words[2],
        LIBRARY_SUFFIX);
    if (!strcmp(words[3], "inspect"))
        return (bridge_save_inspect(&b, words[4]));
    if (!(strstr(words[1], ".save") ? bridge_save_read(&b, words[1])
        : save_from(&b)))
        return (1);
    return (load_into(&b));
}

int main(int argc, char **argv)
{
    if (argc < 4)
        return (2);
    (void)keep_base(argv);
    return (argc > 4 ? run(argc - 3, argv + 3) : rows_run(run));
}
