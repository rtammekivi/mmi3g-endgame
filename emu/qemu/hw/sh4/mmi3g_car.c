/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "qemu/bswap.h"
#include "mmi3g_most.h"

#define RPC_CAR_MENU_OPERATION 0x40
#define RPC_STEERING_WHEEL 0x15
#define RPC_VEHICLE_MODEL_LINE 0x18
#define RPC_REGION_CODE 0x39
#define DATASET_TEL_SETTINGS 3
#define DATASET_CAR_MENU 7
#define TEL_HFP 0x01
#define TEL_BT 0x02

#define FB_CAR_D8 0xd8
#define FB_KOMBI 0xd9
#define FB_CAR_DA 0xda

#define DA_EXTERIOR_LIGHT 0xc0d
#define DA_SOUND_INFO 0xc0e
#define DA_DRIVING_STATE 0xc10
#define DA_DRIVING_INFO 0xc11
#define KOMBI_PARK_DISPLAY 0x484
#define PARK_DISPLAY_REAR_VIEW 2
#define KOMBI_PARK_FRONT 0x482
#define KOMBI_PARK_REAR 0x483
#define D8_REARVIEW 0x41d
#define REARVIEW_LEN 17
#define REARVIEW_ASG_RESPONSE 15
#define REARVIEW_FSG_REQUEST 16
#define D8_REARVIEW_ASG 0x41e
#define FSG_VIS_ON 1

#define KOMBI_KLIMA_ANZEIGE 0x405
#define KLIMA_ANZEIGE_LEN 9
#define KOMBI_KLIMA_TEMP 0x406
#define KLIMA_TEMP_LEN 4
#define KOMBI_KLIMA_LUFT 0x407
#define KLIMA_LUFT_LEN 13
#define KLIMA_POPUP_TEMP 2
#define KLIMA_POPUP_FAN 5
#define KLIMA_TEMP_MIN 55
#define KLIMA_TEMP_MAX 185
#define KLIMA_TEMP_STEP 5
#define KLIMA_FAN_MIN 1
#define KLIMA_FAN_MAX 12

#define KOMBI_FAHRLICHT 0x471
#define FAHRLICHT_LEN 8

#define OP_SET 0x0

#define DIR_FORWARD 1
#define DIR_BACKWARD 2
#define STOP_MOVING 1
#define STOP_STOPPED 2
#define FUEL_OK 1
#define FUEL_LOW 2
#define VELOCITY_THRESHOLD_KMH 5

#define ONES(n) { [0 ... (n) - 1] = 1 }

static const MMI3GMostFkt car_d8_fkts[] = {
    { 0x409, 35, { 0x00 } },
    { 0x40d, 17, { 0x00 } },
    { 0x411, 43, { 0x00 } },
    { 0x417, 22, { 0x00 } },
    { 0x41f, 16, { 0x00 } },
    { 0x421, 25, { 0x00 } },
    { 0x428, 31, { 0x00 } },
    { 0x435, 22, { 0x00 } },
    { 0x437, 15, { 0x00 } },
    { 0x439, 13, { 0x00 } },
    { 0x440, 26, { 0x00 } },
    { 0x445, 14, { 0x00 } },
    { D8_REARVIEW, REARVIEW_LEN, { 0x00 } },
    { D8_REARVIEW_ASG, 3, { 0x00 } },
    { 0x425, 15, { 0x00 } },
    { 0x42a, 40, { 0x00 } },
    { 0x42c, 22, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0, 0, 1, 0,
                   0x00, 0x00, 1, 0x00, 0x00, 2, 0, 0x00, 0x97, 2,
                   0x01, 0x1f } },
    { 0x42f, 19, { 0x00 } },
    { 0x43b, 2, { 0x00 } },
    { 0x443, 17, { 0x00 } },
    { 0 }
};

static const MMI3GMostFkt kombi_fkts[] = {
    { 0x405, 9, { 2, 0, 0, 0 } },
    { 0x406, 4, { 115, 115, 115, 115 } },
    { 0x407, 13, { 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 0, 1, 0 } },
    { 0x408, 7, { 0x00 } },
    { 0x409, 8, { 1, 0, 1, 1, 1, 0, 1, 0 } },
    { 0x410, 4, { 0x00 } },
    { 0x411, 1, { 0x00 } },
    { 0x412, 6, { 1, 1, 1, 1, 0, 0 } },
    { 0x414, 8, { 0, 7, 30, 0, 1, 1, 1, 0 } },
    { 0x415, 8, { 0, 7, 30, 0, 1, 1, 1, 0 } },
    { 0x416, 8, { 0, 7, 30, 0, 1, 1, 1, 0 } },
    { 0x420, 4, { 2, 0, 0, 0 } },
    { 0x421, 4, { 0x00 } },
    { 0x422, 4, { 1, 1, 0, 0 } },
    { 0x430, 2, { 0x00 } },
    { 0x431, 11, { 0x00 } },
    { 0x440, 1, { 1 } },
    { 0x441, 14, { 0x00 } },
    { 0x442, 7, { 0x00 } },
    { 0x450, 1, { 3 } },
    { 0x451, 17, { 0x00 } },
    { 0x452, 5, { 25, 25, 26, 26, 0 } },
    { 0x453, 5, { 25, 25, 26, 26, 0 } },
    { 0x454, 5, { 20, 20, 19, 19, 0 } },
    { 0x460, 1, { 3 } },
    { 0x461, 1, { 1 } },
    { 0x462, 6, { 0x00 } },
    { 0x470, 4, { 30, 1, 1, 1 } },
    { KOMBI_FAHRLICHT, FAHRLICHT_LEN, { 1, 1, 0, 1, 0, 0, 1, 1 } },
    { 0x491, 3, { 0x00 } },
    { 0x500, 6, { 1, 1, 1, 1, 2, 2 } },
    { 0x501, 11, { 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0 } },
    { 0x502, 2, { 0x00 } },
    { 0x550, 6, { 0x00 } },
    { 0x551, 2, { 0x00 } },
    { 0x552, 5, { 0x00 } },
    { 0x553, 5, { 0x00 } },
    { 0x554, 7, { 0x00 } },
    { 0x480, 6, { 1, 1, 1, 1, 1, 0 } },
    { 0x481, 5, ONES(5) },
    { KOMBI_PARK_FRONT, MMI3G_OPS_SECTORS, { 0x00 } },
    { KOMBI_PARK_REAR, MMI3G_OPS_SECTORS, { 0x00 } },
    { 0x484, 3, { 0x00 } },
    { 0x510, 12, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1 } },
    { 0x511, 1, { 0x00 } },
    { 0x512, 3, { 0x00, 0x78, 0x00 } },
    { 0x513, 7, { 0x00 } },
    { 0x520, 3, { 26, 12, 20 } },
    { 0x521, 5, { 12, 0, 0, 0, 0 } },
    { 0x522, 7, { 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00 } },
    { 0x530, 7, { 2, 0, 0x00, 0x97, 2, 0x01, 0x1f } },
    { 0x531, 4, { 0x00 } },
    { 0x540, 3, { 0x00 } },
    { 0 }
};

static const MMI3GMostFkt car_da_fkts[] = {
    { 0xc0a, 9, { 2, 2, 1, 2, 1, 1, 1, 1, 0 } },
    { 0xc0c, 3, { 0x00 } },
    { DA_EXTERIOR_LIGHT, 2, { 0x00 } },
    { DA_SOUND_INFO, 5, { 0x00 } },
    { DA_DRIVING_STATE, 6, { 0x00, 0x00, DIR_FORWARD, STOP_STOPPED } },
    { DA_DRIVING_INFO, 1, { FUEL_OK } },
    { 0xc12, 15, ONES(15) },
    { 0xc1d, 3, { 0x00 } },
    { 0xc37, 0 },
    { 0 }
};


enum {
    MENU_ACC, MENU_INT_LIGHT, MENU_PARKING, MENU_AWV, MENU_LANE_DEPARTURE,
    MENU_LANE_CHANGE, MENU_EXT_LIGHT, MENU_BATTERY, MENU_WINDOW, MENU_AIR_COND,
    MENU_INSTR_CLUSTER, MENU_RDK, MENU_WIPER, MENU_SIA, MENU_SEAT,
    MENU_CENTRAL_LOCK, MENU_COMPASS, MENU_CHARISMA, MENU_OIL_LEVEL, MENU_VIN,
    MENU_CLOCK, MENU_AIR_SUSP, MENU_HUD, MENU_CENTRAL_UNIT_MASTER, MENU_HYBRID,
    MENU_BOARD_BOOK, MENU_MKE, MENU_ENTRIES
};

#define MENU_SHOWN 0x01
#define MENU_WITHOUT_15 0x02
#define MENU_WHILE_DRIVING 0x04
#define MENU_ON (MENU_SHOWN | MENU_WITHOUT_15 | MENU_WHILE_DRIVING)

static const uint8_t car_menu_operation[MENU_ENTRIES] = {
    [MENU_INT_LIGHT] = MENU_ON,
    [MENU_PARKING] = MENU_ON,
    [MENU_EXT_LIGHT] = MENU_ON,
    [MENU_WINDOW] = MENU_ON,
    [MENU_AIR_COND] = MENU_ON,
    [MENU_INSTR_CLUSTER] = MENU_ON,
    [MENU_RDK] = MENU_ON,
    [MENU_WIPER] = MENU_ON,
    [MENU_SIA] = MENU_ON,
    [MENU_CENTRAL_LOCK] = MENU_ON,
    [MENU_CLOCK] = MENU_ON,
};

static uint16_t car_crc(const uint8_t *p, unsigned n)
{
    uint16_t crc = 0xffff;

    while (n--) {
        crc ^= *p++ << 8;
        for (int i = 0; i < 8; i++) {
            crc = crc & 0x8000 ? crc << 1 ^ 0x1021 : crc << 1;
        }
    }
    return crc;
}

static const struct {
    const char *name;
    uint8_t line;
} car_model_lines[] = {
    { "d3", 0 }, { "d4", 1 }, { "c6", 2 }, { "c7", 3 }, { "q7", 4 },
    { "q5", 5 }, { "b8", 6 }, { "ab2", 7 }, { "au250", 8 }, { "tt", 9 },
};

static uint8_t car_model_line = 6;
static bool car_rhd;

bool mmi3g_car_set_model(const char *name)
{
    for (unsigned i = 0; i < ARRAY_SIZE(car_model_lines); i++) {
        if (!strcmp(name, car_model_lines[i].name)) {
            car_model_line = car_model_lines[i].line;
            return true;
        }
    }
    return false;
}

void mmi3g_car_set_rhd(bool rhd)
{
    car_rhd = rhd;
}

static uint8_t car_region;

void mmi3g_car_set_region(uint8_t region)
{
    car_region = region;
}

uint8_t mmi3g_car_region(void)
{
    return car_region;
}

unsigned mmi3g_car_coding(unsigned id, uint8_t *p)
{
    unsigned n = 0;

    if (id == RPC_STEERING_WHEEL) {
        p[0] = car_rhd;
        return 1;
    }
    if (id == RPC_VEHICLE_MODEL_LINE) {
        p[0] = car_model_line;
        return 1;
    }
    if (id == RPC_REGION_CODE) {
        p[0] = car_region;
        return 1;
    }
    if (id != RPC_CAR_MENU_OPERATION) {
        return 0;
    }
    for (unsigned i = 0; i < MENU_ENTRIES; i++) {
        p[n] = car_menu_operation[i];
        stw_be_p(p + n + 1, car_crc(p + n, 1));
        n += 3;
    }
    return n;
}

void mmi3g_car_dataset(unsigned ds, uint8_t *p, unsigned n)
{
    if (ds == DATASET_TEL_SETTINGS && n > 2) {
        p[2] = TEL_HFP | TEL_BT;
    } else if (ds >= DATASET_CAR_MENU &&
               ds < DATASET_CAR_MENU + MENU_MKE && n) {
        p[0] = car_menu_operation[ds - DATASET_CAR_MENU];
    }
}

static uint8_t rearview[REARVIEW_LEN];

void mmi3g_car_drive(MMI3GMostRing *r, const MMI3GCarDrive *d)
{
    unsigned kmh = MIN(lround(d->speed_kmh), 0xffff);
    unsigned rpm = MIN(d->rpm, 0xffff);
    bool fast = kmh > VELOCITY_THRESHOLD_KMH;
    uint8_t light[2] = { d->light };
    uint8_t sound[5] = { 0, rpm >> 8, rpm & 0xff };
    uint8_t state[6] = {
        kmh >> 8, kmh & 0xff, d->reverse ? DIR_BACKWARD : DIR_FORWARD,
        kmh ? STOP_MOVING : STOP_STOPPED, fast, fast,
    };
    uint8_t info[1] = { d->low_fuel ? FUEL_LOW : FUEL_OK };
    uint8_t park[3] = { d->reverse ? PARK_DISPLAY_REAR_VIEW : 0 };
    uint8_t front[MMI3G_OPS_SECTORS] = { 0 };
    uint8_t rear[MMI3G_OPS_SECTORS] = { 0 };

    if (d->reverse) {
        memcpy(front, d->ops_front, sizeof(front));
        memcpy(rear, d->ops_rear, sizeof(rear));
    }

    mmi3g_most_ring_update(r, FB_CAR_DA, DA_EXTERIOR_LIGHT, light,
                           sizeof(light));
    mmi3g_most_ring_update(r, FB_CAR_DA, DA_SOUND_INFO, sound, sizeof(sound));
    mmi3g_most_ring_update(r, FB_CAR_DA, DA_DRIVING_STATE, state,
                           sizeof(state));
    mmi3g_most_ring_update(r, FB_CAR_DA, DA_DRIVING_INFO, info, sizeof(info));
    if (rearview[REARVIEW_FSG_REQUEST] != (d->reverse ? FSG_VIS_ON : 0)) {
        rearview[REARVIEW_FSG_REQUEST] = d->reverse ? FSG_VIS_ON : 0;
        rearview[REARVIEW_ASG_RESPONSE] = 0;
        mmi3g_most_ring_update(r, FB_CAR_D8, D8_REARVIEW, rearview,
                               sizeof(rearview));
    }
    mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_PARK_FRONT, front, sizeof(front));
    mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_PARK_REAR, rear, sizeof(rear));
    mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_PARK_DISPLAY, park, sizeof(park));
}

static uint8_t fahrlicht[FAHRLICHT_LEN];
static uint8_t klima_anzeige[KLIMA_ANZEIGE_LEN];
static uint8_t klima_temp[KLIMA_TEMP_LEN];
static uint8_t klima_luft[KLIMA_LUFT_LEN];

static void kombi_reset(void *opaque)
{
    for (const MMI3GMostFkt *f = kombi_fkts; f->fkt; f++) {
        if (f->fkt == KOMBI_FAHRLICHT) {
            memcpy(fahrlicht, f->def, sizeof(fahrlicht));
        } else if (f->fkt == KOMBI_KLIMA_ANZEIGE) {
            memcpy(klima_anzeige, f->def, sizeof(klima_anzeige));
        } else if (f->fkt == KOMBI_KLIMA_TEMP) {
            memcpy(klima_temp, f->def, sizeof(klima_temp));
        } else if (f->fkt == KOMBI_KLIMA_LUFT) {
            memcpy(klima_luft, f->def, sizeof(klima_luft));
        }
    }
}

void mmi3g_car_climate(MMI3GMostRing *r, const char *action)
{
    if (!strcmp(action, "temp-up")) {
        int next = (int)klima_temp[0] + KLIMA_TEMP_STEP;
        klima_temp[0] = MIN(next, KLIMA_TEMP_MAX);
        mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_KLIMA_TEMP, klima_temp,
                               sizeof(klima_temp));
        klima_anzeige[0] = KLIMA_POPUP_TEMP;
        klima_anzeige[8] = 1;
        mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_KLIMA_ANZEIGE, klima_anzeige,
                               sizeof(klima_anzeige));
    } else if (!strcmp(action, "temp-down")) {
        int next = (int)klima_temp[0] - KLIMA_TEMP_STEP;
        klima_temp[0] = MAX(next, KLIMA_TEMP_MIN);
        mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_KLIMA_TEMP, klima_temp,
                               sizeof(klima_temp));
        klima_anzeige[0] = KLIMA_POPUP_TEMP;
        klima_anzeige[8] = 1;
        mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_KLIMA_ANZEIGE, klima_anzeige,
                               sizeof(klima_anzeige));
    } else if (!strcmp(action, "fan-up")) {
        int next = (int)klima_luft[8] + 1;
        klima_luft[8] = MIN(next, KLIMA_FAN_MAX);
        klima_luft[9] = klima_luft[8];
        klima_luft[11] = 0;
        mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_KLIMA_LUFT, klima_luft,
                               sizeof(klima_luft));
        klima_anzeige[0] = KLIMA_POPUP_FAN;
        klima_anzeige[8] = 1;
        mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_KLIMA_ANZEIGE, klima_anzeige,
                               sizeof(klima_anzeige));
    } else if (!strcmp(action, "fan-down")) {
        int next = (int)klima_luft[8] - 1;
        klima_luft[8] = MAX(next, KLIMA_FAN_MIN);
        klima_luft[9] = klima_luft[8];
        klima_luft[11] = 0;
        mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_KLIMA_LUFT, klima_luft,
                               sizeof(klima_luft));
        klima_anzeige[0] = KLIMA_POPUP_FAN;
        klima_anzeige[8] = 1;
        mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_KLIMA_ANZEIGE, klima_anzeige,
                               sizeof(klima_anzeige));
    } else if (!strcmp(action, "hide")) {
        klima_anzeige[0] = 0;
        klima_anzeige[8] = 0;
        mmi3g_most_ring_update(r, FB_KOMBI, KOMBI_KLIMA_ANZEIGE, klima_anzeige,
                               sizeof(klima_anzeige));
    }
}

static bool kombi_telegram(void *opaque, const MMI3GMostTel *t)
{
    static const uint8_t set_fields[] = { 0, 2, 4, 6 };

    if (t->op != OP_SET) {
        return false;
    }
    if (t->fkt == KOMBI_KLIMA_ANZEIGE) {
        if (t->len >= 1) {
            klima_anzeige[0] = t->data[0];
        }
        if (t->len >= 8) {
            klima_anzeige[8] = t->data[7];
        }
        mmi3g_most_ring_status(opaque, t, t->fkt, klima_anzeige,
                               sizeof(klima_anzeige));
        return true;
    }
    if (t->fkt != KOMBI_FAHRLICHT) {
        return false;
    }
    for (unsigned i = 0; i < MIN(t->len, sizeof(set_fields)); i++) {
        fahrlicht[set_fields[i]] = t->data[i];
    }
    mmi3g_most_ring_status(opaque, t, t->fkt, fahrlicht, sizeof(fahrlicht));
    return true;
}

static void d8_reset(void *opaque)
{
    memset(rearview, 0, sizeof(rearview));
}

static bool d8_telegram(void *opaque, const MMI3GMostTel *t)
{
    if (t->fkt != D8_REARVIEW_ASG || t->op != OP_SET || !t->len) {
        return false;
    }
    mmi3g_most_ring_status(opaque, t, t->fkt, t->data, t->len);
    rearview[REARVIEW_ASG_RESPONSE] = t->data[t->len - 1];
    mmi3g_most_ring_update(opaque, FB_CAR_D8, D8_REARVIEW, rearview,
                           sizeof(rearview));
    return true;
}

static const MMI3GMostHooks d8_hooks = {
    .telegram = d8_telegram,
    .reset = d8_reset,
};

static const MMI3GMostHooks kombi_hooks = {
    .telegram = kombi_telegram,
    .reset = kombi_reset,
};

void mmi3g_car_new(MMI3GMostRing *r)
{
    mmi3g_most_ring_add(r, "gateway", FB_CAR_D8, car_d8_fkts);
    mmi3g_most_ring_add(r, "gateway", FB_KOMBI, kombi_fkts);
    mmi3g_most_ring_add(r, "gateway", FB_CAR_DA, car_da_fkts);
    mmi3g_most_ring_attach(r, "gateway", FB_KOMBI, &kombi_hooks, r);
    mmi3g_most_ring_attach(r, "gateway", FB_CAR_D8, &d8_hooks, r);
}
