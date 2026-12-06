/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifndef UNIT_H
    #define UNIT_H

    #include "config.h"
    #include "toml.h"

typedef struct {
    int fails;
} unit_t;

void unit_check(unit_t *u, bool cond, const char *what);
void unit_take(unit_t *u, const char *text);
void unit_refuse(unit_t *u, const char *text, const char *why);
void unit_read_scalars(unit_t *u);
void unit_read_numbers(unit_t *u);
void unit_refuse_numbers(unit_t *u);
void unit_read_text(unit_t *u);
void unit_read_structure(unit_t *u);
void unit_refuse_structure(unit_t *u);
void unit_match_prefix(unit_t *u);
void unit_compare_scalars(unit_t *u);
void unit_compare_lists(unit_t *u);
void unit_say_values(const char *word);
void unit_check_wholes(unit_t *u);
void unit_check_texts(unit_t *u);
void unit_check_names(unit_t *u);
void unit_check_pairs(unit_t *u);

#endif
