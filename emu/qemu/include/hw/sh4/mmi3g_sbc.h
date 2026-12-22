/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef HW_SH4_MMI3G_SBC_H
#define HW_SH4_MMI3G_SBC_H

#define MMI3G_SBC_MAX_FRAMES 128

typedef struct MMI3GSbc {
    double v[2][160];
    double n8[16][8], n4[16][8];
    bool have_n;
    unsigned crc_errors;
} MMI3GSbc;

int mmi3g_sbc_frame_len(const uint8_t *p, unsigned len);
int mmi3g_sbc_decode(MMI3GSbc *s, const uint8_t *p, unsigned len,
                     int16_t *pcm, int *rate, int *frames);
void mmi3g_sbc_reset(MMI3GSbc *s);

#endif
