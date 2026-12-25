/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <string.h>

#include "rig.h"

uint64_t rig_next(uint64_t *s)
{
    *s ^= *s << 13;
    *s ^= *s >> 7;
    *s ^= *s << 17;
    return (*s);
}

static uint32_t rule_mode(const char *name)
{
    static const char *const NAMES[] = { "pos", "pos-short", "angle",
        "angle-short", "chain", "chain-off", "quat", "quat-short",
        "quat-any", "float" };
    static const uint32_t MODES[] = { 0, RULE_SHORT, RULE_ANGLE, RULE_ANGLE
        | RULE_SHORT, RULE_CHAIN | RULE_EACH, RULE_EACH, RULE_QUAT, RULE_QUAT
        | RULE_SHORT, RULE_QUAT | RULE_ANY, RULE_FLOAT };

    for (uint32_t i = 0; i < sizeof(NAMES) / sizeof(NAMES[0]); i++)
        if (!strcmp(name, NAMES[i]))
            return (MODES[i]);
    return (UINT32_MAX);
}

static bool rule_seed(uint64_t seed, uint32_t mode, char *fault)
{
    if (mode & RULE_QUAT)
        return (rig_quat_seed(seed, mode, fault));
    if (mode & RULE_FLOAT)
        return (rig_float_seed(seed, mode, fault));
    return (rig_rule_seed(seed, mode, fault));
}

static int rig_rule(const char *arg)
{
    char name[16] = "";
    uint32_t first = 0;
    uint32_t count = 0;
    uint32_t mode = UINT32_MAX;
    char fault[RIG_FAULT_MOST] = "";

    (void)sscanf(arg, "%15[a-z-]:%u:%u", name, &first, &count);
    mode = rule_mode(name);
    count = mode == UINT32_MAX ? 0 : count;
    for (uint32_t seed = first; seed < first + count; seed++)
        if (!rule_seed(seed, mode, fault)) {
            printf("rule %s: %s\n", name, fault);
            return (1);
        }
    printf("rule %s: %u seeds hold\n", name, count);
    return (0);
}

int rig_direct(const char *word)
{
    if (!strncmp(word, "mix:", 4))
        return (rig_mix(word + 4));
    if (!strncmp(word, "rule:", 5))
        return (rig_rule(word + 5));
    return (-1);
}
