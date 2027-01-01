#ifndef CPD_AVCC_H
#define CPD_AVCC_H

#include <stddef.h>
#include <stdint.h>

size_t avcc_annexb(const uint8_t *rec, size_t len, uint8_t *out, size_t cap);

#endif
