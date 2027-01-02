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

#define MMI3G_MOST_VALUE_MAX 240

typedef struct {
    uint16_t fkt;
    uint8_t len;
    uint8_t def[MMI3G_MOST_VALUE_MAX];
} MMI3GMostFkt;

typedef struct {
    bool (*telegram)(void *opaque, const MMI3GMostTel *t);
    void (*reset)(void *opaque);
} MMI3GMostHooks;

void mmi3g_ioc_most_send(MMI3GIOC *s, const MMI3GMostTel *t);
void mmi3g_ioc_most_event(MMI3GIOC *s, const uint8_t *p, unsigned n);

typedef struct MMI3GIOCDtc MMI3GIOCDtc;

MMI3GIOCDtc *mmi3g_ioc_dtc_new(MMI3GIOC *ioc);
void mmi3g_ioc_dtc_reset(MMI3GIOCDtc *d);
bool mmi3g_ioc_dtc_telegram(MMI3GIOCDtc *d, const MMI3GMostTel *t);
unsigned mmi3g_ioc_dtc_tester(MMI3GIOCDtc *d, const uint8_t *p, unsigned n,
                              uint8_t *r);

MMI3GMostRing *mmi3g_ioc_most_ring(MMI3GIOC *s);
MMI3GMostRing *mmi3g_most_ring_new(MMI3GIOC *ioc);
void mmi3g_most_ring_reset(MMI3GMostRing *r);
void mmi3g_most_ring_net_on(MMI3GMostRing *r);
void mmi3g_most_ring_telegram(MMI3GMostRing *r, const MMI3GMostTel *t);
void mmi3g_most_ring_add(MMI3GMostRing *r, const char *node, uint8_t fblock,
                         const MMI3GMostFkt *fkts);
void mmi3g_most_ring_attach(MMI3GMostRing *r, const char *node,
                            uint8_t fblock, const MMI3GMostHooks *hooks,
                            void *opaque);
void mmi3g_most_ring_update(MMI3GMostRing *r, uint8_t fblock, uint16_t fkt,
                            const uint8_t *p, unsigned len);
void mmi3g_most_ring_status(MMI3GMostRing *r, const MMI3GMostTel *req,
                            uint16_t fkt, const uint8_t *p, unsigned len);
void mmi3g_most_ring_reply(MMI3GMostRing *r, const MMI3GMostTel *req,
                           uint8_t op, const uint8_t *p, unsigned len);

void mmi3g_tuner_new(MMI3GMostRing *r, MMI3GIOC *ioc);
void mmi3g_car_new(MMI3GMostRing *r);
void mmi3g_cluster_new(MMI3GMostRing *r);

#define MMI3G_OPS_SECTORS 4

typedef struct {
    double speed_kmh;
    bool reverse;
    unsigned rpm;
    bool light;
    bool low_fuel;
    uint8_t ops_front[MMI3G_OPS_SECTORS];
    uint8_t ops_rear[MMI3G_OPS_SECTORS];
} MMI3GCarDrive;

void mmi3g_car_drive(MMI3GMostRing *r, const MMI3GCarDrive *d);
void mmi3g_car_climate(MMI3GMostRing *r, const char *action);
unsigned mmi3g_car_coding(unsigned id, uint8_t *p);
void mmi3g_car_dataset(unsigned ds, uint8_t *p, unsigned n);

MMI3GMostSync *mmi3g_most_sync_new(MMI3GIOC *ioc);
void mmi3g_most_sync_reset(MMI3GMostSync *s);
bool mmi3g_most_sync_nal(MMI3GMostSync *s, const uint8_t *p, unsigned n);
void mmi3g_most_sync_telegram(MMI3GMostSync *s, const MMI3GMostTel *t);
unsigned mmi3g_most_sync_ext_alloc(MMI3GMostSync *s, uint8_t fblock,
                                   uint8_t srcnr, uint8_t *ch);
void mmi3g_most_sync_ext_free(MMI3GMostSync *s, uint8_t fblock, uint8_t srcnr);
void mmi3g_most_sync_ext_pcm(MMI3GMostSync *s, uint8_t fblock,
                             const int16_t *frames, unsigned count,
                             unsigned voices, unsigned rate);
const char *mmi3g_most_sync_dir(MMI3GMostSync *s);
void mmi3g_most_sync_attach(MMI3GMostSync *s, MMI3GMostRing *r);

typedef struct MMI3GAmp MMI3GAmp;

MMI3GAmp *mmi3g_amp_new(void);
void mmi3g_amp_reset(MMI3GAmp *a);
void mmi3g_amp_set_dir(MMI3GAmp *a, const char *dir);
void mmi3g_amp_connect(MMI3GAmp *a, uint8_t nr);
void mmi3g_amp_disconnect(MMI3GAmp *a, uint8_t nr);
unsigned mmi3g_amp_sink_bytes(MMI3GAmp *a, uint8_t nr);
void mmi3g_amp_mute(MMI3GAmp *a, uint8_t nr, bool on);
void mmi3g_amp_volume(MMI3GAmp *a, uint8_t nr, uint8_t vol, unsigned ms);
void mmi3g_amp_level(MMI3GAmp *a, uint8_t nr, int level, int balance,
                     int fader);
void mmi3g_amp_input_gain(MMI3GAmp *a, uint8_t nr, int8_t db);
void mmi3g_amp_tone(MMI3GAmp *a, int bass, int treble);
void mmi3g_amp_pcm(MMI3GAmp *a, uint8_t nr, const int16_t *st,
                   unsigned frames);

#endif
