/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rules_config.h"

static void put_piece(uint64_t *s, char quote, rules_texts_t *x)
{
    static const char *const SAID[] = { "\\\"", "\\\\", "\\n", "\\u00e9",
        "\\U0001F600", "'", "a", "]", "#", ", " };
    static const char *const MEANS[] = { "\"", "\\", "\n", "\xC3\xA9",
        "\xF0\x9F\x98\x80", "'", "a", "]", "#", ", " };
    static const char *const RAW[] = { "\"", "\\", "b", "]", "#", ", " };
    const uint64_t pick = rules_next(s);
    const char *said = RAW[pick % 6];
    const char *means = said;

    if (quote == '"') {
        said = SAID[pick % 10];
        means = MEANS[pick % 10];
    }
    strcpy(x->said + x->said_len, said);
    strcpy(x->means + x->means_len, means);
    x->said_len += strlen(said);
    x->means_len += strlen(means);
}

static void put_text(uint64_t *s, rules_texts_t *x, bool ends)
{
    const char quote = rules_next(s) % 3 ? '"' : '\'';

    x->said[x->said_len++] = quote;
    for (uint64_t i = rules_next(s) % 12; i > 0; i--)
        put_piece(s, quote, x);
    if (ends)
        x->said[x->said_len++] = quote;
    x->said[x->said_len++] = ',';
    x->means[x->means_len++] = '\0';
}

static void draw_texts(uint64_t *s, uint32_t index, rules_texts_t *x)
{
    x->count = index ? 1 + (uint32_t)(rules_next(s) % RULES_KEYS) : RULES_KEYS;
    x->ends = index != 1 && rules_next(s) % 6;
    x->means_len = 0;
    x->said_len = strlen(strcpy(x->said, "k = ["));
    for (uint32_t i = 0; i < x->count; i++)
        put_text(s, x, x->ends || i + 1 < x->count);
    strcpy(x->said + x->said_len, "]\n");
}

static const char *check_texts(const rules_texts_t *x, const config_t *c,
    bool read)
{
    const value_t *list = read ? &c->files[0].toml.entries[0].value : nullptr;
    const char *means = x->means;

    if (*rules_asked() > 4 * x->said_len + RULES_PATH * 4)
        return ("the texts take more memory than 4 times their file");
    if (read != x->ends)
        return ("a list with a text with no end is read, or a right one not");
    if (!read)
        return (strstr(rules_heard()->text, ":1: text with no end\n")
            ? nullptr : "a text with no end is not told");
    for (uint32_t i = 0; i < x->count && i < list->count; i++) {
        if (strcmp(list->items[i].text, means))
            return ("a text is not the one that the file states");
        means += strlen(means) + 1;
    }
    return (list->count == x->count ? nullptr : "a list lost a text");
}

bool rules_texts(rules_try_t *t)
{
    static rules_texts_t x;
    char path[RULES_PATH];
    uint64_t s = t->seed * RULES_SPREAD | 1;
    config_t c = {};
    const char *why = "the file is not written";

    draw_texts(&s, t->index, &x);
    x.means[0] ^= t->mutant;
    rules_make_path(path, RULES_PATH, "rules_texts.toml");
    rules_hear_clear();
    if (rules_put_file(path, x.said)) {
        *rules_asked() = 0;
        why = check_texts(&x, &c, config_read(&c, path));
    }
    t->reach[x.ends ? TEXTS_READ : TEXTS_END]++;
    t->reach[TEXTS_MANY] += x.count > 100;
    config_free(&c);
    if (why)
        snprintf(t->fault, RULES_FAULT, "%s: %u texts", why, x.count);
    return (!why);
}
