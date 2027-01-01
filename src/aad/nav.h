#ifndef AAD_NAV_H
#define AAD_NAV_H

#include "aa.h"

typedef void nav_send(const char *line);

void nav_lines(const struct aa_nav *nav, nav_send *say);
void nav_reset(void);

#endif
