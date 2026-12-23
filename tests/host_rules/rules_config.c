/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdarg.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "say.h"
#include "rows.h"

constexpr size_t HEARD = 65'536;
constexpr int KEYS = 400;

static char heard[HEARD];
static size_t heard_used;
static const char *seeds_path;

static void hear(const char *format, va_list args)
{
    int n = vsnprintf(heard + heard_used, HEARD - heard_used, format, args);

    if (n > 0 && heard_used + (size_t)n < HEARD)
        heard_used += (size_t)n;
}

void say_part(const char *format, ...)
{
    va_list args;

    va_start(args, format);
    hear(format, args);
    va_end(args);
}

void say(const char *format, ...)
{
    va_list args;

    va_start(args, format);
    hear(format, args);
    va_end(args);
}

static uint64_t next(uint64_t *s)
{
    *s ^= *s << 13;
    *s ^= *s >> 7;
    *s ^= *s << 17;
    return (*s);
}

static bool put_file(const char *path, const char *text)
{
    FILE *f = fopen(path, "wb");

    if (!f)
        return (false);
    fputs(text, f);
    return (fclose(f) == 0);
}

static void make_path(char *path, size_t size, const char *name)
{
    static unsigned tag;
    const char *slash = strrchr(seeds_path, '/');
    const char *back = strrchr(seeds_path, '\');
    int folder = 0;
    FILE *f = nullptr;

    if (back > slash)
        slash = back;
    folder = slash ? (int)(slash - seeds_path) + 1 : 0;
    while (!tag) {
        snprintf(path, size, "%.*scopy%u", folder, seeds_path, ++tag);
        f = fopen(path, "wx");
        tag = f ? tag : 0;
        tag += !f && errno != EEXIST ? 1 : 0;
    }
    if (f)
        fclose(f);
    snprintf(path, size, "%.*scopy%u_%s", folder, seeds_path, tag, name);
}

static void make_key(uint64_t *s, char *key)
{
    int len = 1 + (int)(next(s) % KEYS);

    key[0] = 'z';
    key[1] = 'q';
    for (int i = 0; i < len; i++)
        key[2 + i] = (char)('a' + next(s) % 26);
    key[2 + len] = '\0';
}

static bool twice(uint64_t seed, bool mutant, char *fault)
{
    static char text[16'384];
    char path[1024];
    char want[1200];
    uint64_t s = seed | 1;
    uint32_t keys = 1 + (uint32_t)(next(&s) % 20);
    uint32_t again = (uint32_t)(next(&s) % keys);
    size_t used = 0;
    config_t c = {};
    bool read = false;

    for (uint32_t i = 0; i < keys; i++)
        used += (size_t)snprintf(text + used, sizeof(text) - used,
            "k%u = %u\n", i, (uint32_t)(next(&s) % 1000));
    snprintf(text + used, sizeof(text) - used, "k%u = 1\n",
        mutant ? keys : again);
    make_path(path, sizeof(path), "rules_twice.toml");
    if (!put_file(path, text))
        return (strcpy(fault, "cannot write the file"), false);
    heard_used = 0;
    heard[0] = '\0';
    read = config_read(&c, path);
    config_free(&c);
    snprintf(want, sizeof(want), "refused: %s:%u: a key stated twice\n",
        path, keys + 1);
    if (read)
        return (strcpy(fault, "the file is read"), false);
    if (!strstr(heard, want))
        return (snprintf(fault, 256, "no line: %.200s", want), false);
    return (true);
}

static bool unknown(uint64_t seed, bool mutant, char *fault)
{
    static char text[16'384];
    char key[KEYS + 4];
    char path[1024];
    static char want[2048];
    uint64_t s = seed | 1;
    uint32_t blank = (uint32_t)(next(&s) % 20);
    size_t used = 0;
    config_t c = {};
    uint32_t refused = 0;

    make_key(&s, key);
    for (uint32_t i = 0; i < blank; i++)
        used += (size_t)snprintf(text + used, sizeof(text) - used, "\n");
    snprintf(text + used, sizeof(text) - used, "%s = 1\n",
        mutant ? "rounds" : key);
    make_path(path, sizeof(path), "rules_unknown.toml");
    if (!put_file(path, text))
        return (strcpy(fault, "cannot write the file"), false);
    heard_used = 0;
    heard[0] = '\0';
    if (!config_read(&c, path)) {
        config_free(&c);
        return (strcpy(fault, "the file is not read"), false);
    }
    refused = config_check(&c);
    config_free(&c);
    snprintf(want, sizeof(want), "refused: %s:%u: %s: no key of "
        "Bridge-Host's or Bridge's\n", path, blank + 1, key);
    if (refused != 1)
        return (snprintf(fault, 256, "%u refused, not 1", refused), false);
    if (!strstr(heard, want))
        return (snprintf(fault, 256, "no whole line for a key of %zu bytes",
            strlen(key)), false);
    return (true);
}

static int run(int count, char **words)
{
    bool mutant = count > 2;
    bool (*rule)(uint64_t, bool, char *) = nullptr;
    FILE *f = fopen(seeds_path, "r");
    char line[64];
    char fault[256];
    int seeds = 0;
    int broken = 0;

    if (count > 1 && !strcmp(words[1], "twice"))
        rule = twice;
    if (count > 1 && !strcmp(words[1], "unknown"))
        rule = unknown;
    if (!rule || !f)
        return (f ? fclose(f) : 0, printf("no such rule\n"), 2);
    while (fgets(line, sizeof(line), f)) {
        uint64_t seed = strtoull(line, nullptr, 10);

        seeds++;
        fault[0] = '\0';
        if (!rule(seed, mutant, fault)) {
            printf("seed %llu: %s\n", (unsigned long long)seed, fault);
            broken++;
        }
    }
    fclose(f);
    if (!broken)
        printf("rule %s: %d seeds pass\n", words[1], seeds);
    return (broken ? 1 : 0);
}

int main(int count, char **words)
{
    if (count < 2)
        return (printf("give the path of the seeds\n"), 2);
    seeds_path = words[1];
    return (rows_run(run));
}
