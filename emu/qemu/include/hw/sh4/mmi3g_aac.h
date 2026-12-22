/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef HW_SH4_MMI3G_AAC_H
#define HW_SH4_MMI3G_AAC_H

#define MMI3G_AAC_FRAME 1024

typedef struct MMI3GAac MMI3GAac;

MMI3GAac *mmi3g_aac_new(void);
void mmi3g_aac_free(MMI3GAac *a);
void mmi3g_aac_reset(MMI3GAac *a);
void mmi3g_aac_set_rate(MMI3GAac *a, int rate);
int mmi3g_aac_asc(MMI3GAac *a, const uint8_t *p, unsigned len);
int mmi3g_aac_decode(MMI3GAac *a, const uint8_t *p, unsigned len, int16_t *pcm, int *rate);
unsigned mmi3g_aac_errors(MMI3GAac *a);

#endif
