/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include "deploy.h"

int content_take_left(content_t *c)
{
    int left = 0;

    for (uint32_t i = 0; i < c->dp->d.files; i++)
        left += c->files[i].found;
    return (left);
}
