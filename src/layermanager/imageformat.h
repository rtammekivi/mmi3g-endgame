#ifndef IMAGEFORMAT_H
#define IMAGEFORMAT_H

#include "gf.h"

typedef unsigned img_format_t;

gf_format_t imgFormatToGf(img_format_t format) __asm__("FUN_08050268");
img_format_t gfFormatToImg(gf_format_t format) __asm__("FUN_08050298");

#endif
