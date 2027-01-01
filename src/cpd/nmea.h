#ifndef CPD_NMEA_H
#define CPD_NMEA_H

#include <stddef.h>

#include "gps.h"

int nmea_fix(const struct aa_location *loc, int satellites, char *out, size_t cap);

#endif
