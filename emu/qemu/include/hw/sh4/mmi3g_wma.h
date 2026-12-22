/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef HW_SH4_MMI3G_WMA_H
#define HW_SH4_MMI3G_WMA_H

typedef struct MMI3GWma MMI3GWma;
typedef void (*MMI3GWmaSink)(void *opaque, const int16_t *pcm, unsigned frames, unsigned rate);

MMI3GWma *mmi3g_wma_new(void);
void mmi3g_wma_free(MMI3GWma *w);
int mmi3g_wma_init(MMI3GWma *w, int version, int rate, int channels, int bitrate, int block_align,
                   int flags2);
void mmi3g_wma_reset(MMI3GWma *w);
int mmi3g_wma_decode(MMI3GWma *w, const uint8_t *p, unsigned len, MMI3GWmaSink sink, void *opaque);
int mmi3g_wma_flush(MMI3GWma *w, MMI3GWmaSink sink, void *opaque);
unsigned mmi3g_wma_errors(MMI3GWma *w);

#endif
