/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include "qemu/bswap.h"
#include "mmi3g_most.h"

#define RPC_CAR_MENU_OPERATION 0x40
#define DATASET_TEL_SETTINGS 3
#define TEL_HFP 0x01
#define TEL_BT 0x02

#define FB_CAR_D8 0xd8
#define FB_KOMBI 0xd9
#define FB_CAR_DA 0xda

#define ONES(n) { [0 ... (n) - 1] = 1 }

static const MMI3GMostFkt car_d8_fkts[] = {
    { 0x405, 78, { 0x00 } },
    { 0x409, 35, { 0x00 } },
    { 0x40d, 17, { 0x00 } },
    { 0x411, 43, { 0x00 } },
    { 0x417, 22, { 0x00 } },
    { 0x419, 13, { 0x00 } },
    { 0x41f, 16, { 0x00 } },
    { 0x421, 25, { 0x00 } },
    { 0x428, 31, { 0x00 } },
    { 0x433, 56, { 0x00 } },
    { 0x435, 22, { 0x00 } },
    { 0x437, 15, { 0x00 } },
    { 0x439, 13, { 0x00 } },
    { 0x440, 26, { 0x00 } },
    { 0x445, 14, { 0x00 } },
    { 0x41b, 29, { 0x00 } },
    { 0x41d, 17, { 0x00 } },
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
    { 0x405, 9, { 0x00 } },
    { 0x406, 4, { 115, 115, 115, 115 } },
    { 0x407, 13, { 0x00 } },
    { 0x408, 5, { 0x00 } },
    { 0x409, 8, { 1, 0, 1, 1, 1, 0, 1, 0 } },
    { 0x410, 4, { 0x00 } },
    { 0x411, 1, { 0x00 } },
    { 0x412, 6, { 0x00 } },
    { 0x414, 8, { 0, 7, 30, 0, 1, 1, 1, 0 } },
    { 0x415, 8, { 0, 7, 30, 0, 1, 1, 1, 0 } },
    { 0x416, 8, { 0, 7, 30, 0, 1, 1, 1, 0 } },
    { 0x420, 4, { 0x00 } },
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
    { 0x470, 4, { 0x00 } },
    { 0x471, 8, { 0x00 } },
    { 0x491, 3, { 0x00 } },
    { 0x500, 6, { 1, 1, 1, 1, 2, 2 } },
    { 0x501, 11, { 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0 } },
    { 0x502, 2, { 0x00 } },
    { 0x550, 6, { 0x00 } },
    { 0x551, 2, { 0x00 } },
    { 0x552, 5, { 0x00 } },
    { 0x553, 5, { 0x00 } },
    { 0x554, 7, { 0x00 } },
    { 0x480, 6, ONES(6) },
    { 0x481, 5, { 0x00, 0x00, 0x00, 0x01, 0x00 } },
    { 0x482, 4, { 0x00 } },
    { 0x483, 4, { 0x00 } },
    { 0x484, 3, { 0x00 } },
    { 0x510, 12, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1 } },
    { 0x511, 1, { 0x00 } },
    { 0x512, 3, { 0x00, 0x78, 0x00 } },
    { 0x513, 7, { 0x00 } },
    { 0x520, 3, { 26, 12, 20 } },
    { 0x521, 5, { 12, 0, 0, 0, 0 } },
    { 0x522, 7, { 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00 } },
    { 0x530, 7, { 2, 0, 0x00, 0x97, 2, 0x01, 0x1f } },
    { 0x531, 4, { 0x00 } },
    { 0x540, 3, { 0x00 } },
    { 0 }
};

static const MMI3GMostFkt car_da_fkts[] = {
    { 0xc0a, 9, { 2, 2, 1, 2, 1, 1, 1, 1, 0 } },
    { 0xc0c, 3, { 0x00 } },
    { 0xc0d, 2, { 0x00 } },
    { 0xc0e, 5, { 0x00 } },
    { 0xc10, 6, { 0x00 } },
    { 0xc11, 1, { 0x00 } },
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

unsigned mmi3g_car_coding(unsigned id, uint8_t *p)
{
    unsigned n = 0;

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
    }
}

void mmi3g_car_new(MMI3GMostRing *r)
{
    mmi3g_most_ring_add(r, "gateway", FB_CAR_D8, car_d8_fkts);
    mmi3g_most_ring_add(r, "gateway", FB_KOMBI, kombi_fkts);
    mmi3g_most_ring_add(r, "gateway", FB_CAR_DA, car_da_fkts);
}
