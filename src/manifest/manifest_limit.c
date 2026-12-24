/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "manifest_inside.h"

constexpr size_t WORDS_MOST = 65'536;

bool manifest_fits(size_t bytes)
{
    return (bytes <= WORDS_MOST);
}
