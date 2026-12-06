/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "deploy_test.h"
#include "file_bytes.h"

static bool write_bytes(const char *path, const char *bytes, size_t len)
{
    FILE *out = nullptr;
    bool written = false;

    (void)remove(path);
    out = fopen(path, "wb");
    written = out && fwrite(bytes, 1, len, out) == len;
    if (out)
        fclose(out);
    return (written);
}

static int look_after(deploy_content_t *c, const char *from, const char *to)
{
    size_t len = 0;
    size_t old_len = 0;
    char *bytes = read_whole(from, &len);
    char *old = read_whole(to, &old_len);
    int did = -2;

    if (bytes && write_bytes(to, bytes, len))
        did = deploy_content_look(c, DEPLOY_LOOK_ALL);
    if (old)
        (void)write_bytes(to, old, old_len);
    else
        (void)remove(to);
    free(bytes);
    free(old);
    return (did);
}

int run_content(int count, char **words)
{
    deploy_t *d = deploy_open(words[2], "copies");
    const deploy_bridge_t bridge = make_fake_bridge(words[3]);
    deploy_content_t *c = d ? deploy_content_open(d, &bridge) : nullptr;

    if (!c) {
        printf("%s\n", d ? "no content" : "no deployment");
        deploy_close(d);
        return (1);
    }
    printf("first %d\n", deploy_content_look(c, DEPLOY_LOOK_FIRST));
    if (count == 6)
        printf("again %d\n", look_after(c, words[4], words[5]));
    deploy_content_unload(c);
    printf("failed %d\n", deploy_content_failed(c));
    deploy_content_close(c);
    deploy_close(d);
    return (0);
}
