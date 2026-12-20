/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef HW_SH4_MMI3G_MOST_H
#define HW_SH4_MMI3G_MOST_H

#include "hw/sh4/mmi3g.h"

typedef struct {
    uint16_t addr;
    uint8_t fblock, inst;
    uint16_t fkt;
    uint8_t op;
    uint16_t len;
    const uint8_t *data;
} MMI3GMostTel;

typedef struct MMI3GMostRing MMI3GMostRing;

void mmi3g_ioc_most_send(MMI3GIOC *s, const MMI3GMostTel *t);
void mmi3g_ioc_most_event(MMI3GIOC *s, const uint8_t *p, unsigned n);

MMI3GMostRing *mmi3g_most_ring_new(MMI3GIOC *ioc);
void mmi3g_most_ring_reset(MMI3GMostRing *r);
void mmi3g_most_ring_net_on(MMI3GMostRing *r);
void mmi3g_most_ring_telegram(MMI3GMostRing *r, const MMI3GMostTel *t);

#endif
