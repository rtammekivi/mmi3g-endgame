/* SPDX-License-Identifier: GPL-2.0-or-later */

#include "qemu/osdep.h"
#include <math.h>
#include "qemu/log.h"
#include "qemu/bswap.h"
#include "qemu/timer.h"
#include "hw/sh4/mmi3g.h"
#include "mmi3g_most.h"

#define CH_SENSORS 5
#define PERIOD_MS 160
#define TEMP_EVERY 6
#define SAMPLES 160
#define GYRO_ZERO 512
#define GYRO_DPS_PER_LSB 0.25
#define ACC_ZERO 512
#define ACC_G 155
#define TICKS_PER_M (48 / 1.96)
#define WHEELS 4

enum {
    TAG_LIST = 0,
    TAG_GYRO = 1,
    TAG_WHEELS = 2,
    TAG_DIRECTION = 3,
    TAG_GYRO_TEMP = 15,
    TAG_ACCEL = 16,
};

enum {
    DIR_FORWARD = 1,
    DIR_BACKWARD = 2,
};

enum {
    TERMINAL_S_OFF = 1,
    TERMINAL_S_ON = 2,
    TERMINAL_15_OFF = 3,
    TERMINAL_15_ON = 4,
};

enum {
    FKT_NOTIFICATION = 0x001,
    FKT_SW_INFO = 0xd01,
    FKT_DU_READ = 0xd04,
    FKT_HW_VERSION = 0xd05,
    FKT_MOST_VERSION = 0xd09,
    FKT_VOLTAGE = 0xd0a,
    FKT_GW_READ = 0xd0e,
    FKT_AMI = 0xd11,
};

enum {
    OP_SET = 0x0,
    OP_GET = 0x1,
    OP_SETGET = 0x2,
    OP_STATUS = 0xc,
};

#define NOTIFY_SET_FUNCTION 1
#define GW_CONNECTED_HUC_BTHS 0x32d
#define FBLOCK_DATA_MAX 0x40
#define SW_NAME_LEN 10

typedef struct {
    uint8_t day, month, year;
} IOCVersion;

static const char sw_name[] = "V850 1590";
static const IOCVersion sw_appl = { 12, 3, 10 };
static const uint8_t hw_sample = 0xd1;
static const uint8_t most_version[20] = {
    0x01, 0x10, 0x07, 0x02, 0x01, 0x11,
};

static const uint8_t ops_rear_default[MMI3G_OPS_SECTORS] = { 3, 7, 9, 2 };

struct MMI3GIOCVehicle {
    MMI3GIOC *ioc;
    QEMUTimer *timer;
    bool open;
    unsigned frames;

    double speed_kmh;
    bool reverse;
    bool ignition;
    bool key;
    bool ignition_seen;
    double temp_c;
    double yaw_dps;
    double voltage;
    unsigned rpm;
    bool light;
    bool low_fuel;
    uint8_t ops_front[MMI3G_OPS_SECTORS];
    uint8_t ops_rear[MMI3G_OPS_SECTORS];
    uint8_t ami;
    bool ami_notify;

    double wheel_frac;
    uint16_t wheel[WHEELS];
    uint32_t gyro_sum;
    double gyro_frac;
    uint16_t gyro_count;
    uint32_t acc_sum[3];
    uint16_t acc_count;
};

static void vehicle_most(MMI3GIOCVehicle *v)
{
    MMI3GCarDrive d = {
        .speed_kmh = v->speed_kmh, .reverse = v->reverse, .rpm = v->rpm,
        .light = v->light, .low_fuel = v->low_fuel,
    };

    MMI3GMostRing *r = mmi3g_ioc_most_ring(v->ioc);

    memcpy(d.ops_front, v->ops_front, sizeof(d.ops_front));
    memcpy(d.ops_rear, v->ops_rear, sizeof(d.ops_rear));
    if (r) {
        mmi3g_car_drive(r, &d);
    }
}

static unsigned item(uint8_t *p, uint8_t tag, uint8_t sub, const void *data,
                     unsigned len, uint16_t ms)
{
    p[0] = tag;
    p[1] = sub;
    stw_le_p(p + 2, len);
    memcpy(p + 4, data, len);
    stw_le_p(p + 4 + len, ms);
    return len + 6;
}

static void vehicle_step(MMI3GIOCVehicle *v)
{
    double ticks = v->speed_kmh / 3.6 * TICKS_PER_M * PERIOD_MS / 1000 +
                   v->wheel_frac;
    double gyro = GYRO_ZERO * (double)SAMPLES +
                  v->yaw_dps / GYRO_DPS_PER_LSB * SAMPLES + v->gyro_frac;
    unsigned whole = ticks;
    uint32_t g = gyro;

    v->wheel_frac = ticks - whole;
    for (int i = 0; i < WHEELS; i++) {
        v->wheel[i] += whole;
    }
    v->gyro_frac = gyro - g;
    v->gyro_sum += g;
    v->gyro_count += SAMPLES;
    v->acc_sum[0] += ACC_ZERO * SAMPLES;
    v->acc_sum[1] += ACC_ZERO * SAMPLES;
    v->acc_sum[2] += (ACC_ZERO + ACC_G) * SAMPLES;
    v->acc_count += SAMPLES;
}

static void vehicle_send(MMI3GIOCVehicle *v)
{
    uint16_t ms = qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL);
    uint8_t f[128], d[16];
    unsigned n = 4, count = 0;

    stl_le_p(d, v->gyro_sum);
    stw_le_p(d + 4, v->gyro_count);
    n += item(f + n, TAG_GYRO, 0, d, 6, ms);
    count++;

    for (int i = 0; i < WHEELS; i++) {
        stw_le_p(d + 2 * i, v->wheel[i]);
    }
    n += item(f + n, TAG_WHEELS, 0x0f, d, 2 * WHEELS, ms);
    count++;

    memset(d, 0, WHEELS);
    d[0] = v->reverse ? DIR_BACKWARD : DIR_FORWARD;
    n += item(f + n, TAG_DIRECTION, 0x0f, d, WHEELS, ms);
    count++;

    for (int i = 0; i < 3; i++) {
        stl_le_p(d + 4 * i, v->acc_sum[i]);
    }
    stw_le_p(d + 12, v->acc_count);
    n += item(f + n, TAG_ACCEL, 0, d, 14, ms);
    count++;

    if (v->frames % TEMP_EVERY == 0) {
        memset(d, 0, 16);
        stw_le_p(d + 2, (int16_t)lround(v->temp_c * 10));
        n += item(f + n, TAG_GYRO_TEMP, 0x02, d, 16, ms);
        count++;
    }

    f[0] = TAG_LIST;
    f[1] = count;
    stw_le_p(f + 2, n - 4);
    stw_le_p(f + n, ms);
    mmi3g_ioc_queue(v->ioc, CH_SENSORS, f, n + 2);
}

static void vehicle_tick(void *opaque)
{
    MMI3GIOCVehicle *v = opaque;

    vehicle_step(v);
    vehicle_send(v);
    v->frames++;
    timer_mod(v->timer, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + PERIOD_MS);
}

void mmi3g_ioc_vehicle_open(MMI3GIOCVehicle *v, bool open)
{
    if (open == v->open) {
        return;
    }
    v->open = open;
    if (open) {
        timer_mod(v->timer, qemu_clock_get_ms(QEMU_CLOCK_VIRTUAL) + PERIOD_MS);
    } else {
        timer_del(v->timer);
    }
}

uint8_t mmi3g_ioc_vehicle_terminal(MMI3GIOCVehicle *v)
{
    if (!v->key) {
        v->ignition_seen = false;
        return TERMINAL_S_OFF;
    }
    if (v->ignition) {
        v->ignition_seen = true;
        return TERMINAL_15_ON;
    }
    return v->ignition_seen ? TERMINAL_15_OFF : TERMINAL_S_ON;
}

static void put_version(uint8_t *r, unsigned *n, const IOCVersion *ver)
{
    r[(*n)++] = ver->day;
    r[(*n)++] = ver->month;
    r[(*n)++] = ver->year;
}

static bool fblock_status(MMI3GIOCVehicle *v, uint16_t fkt, const uint8_t *p,
                          unsigned len, uint8_t *r, unsigned *n)
{
    *n = 0;
    switch (fkt) {
    case FKT_SW_INFO:
        memset(r, 0, SW_NAME_LEN);
        memcpy(r, sw_name, MIN(strlen(sw_name), SW_NAME_LEN));
        *n = SW_NAME_LEN;
        put_version(r, n, &sw_appl);
        return true;
    case FKT_HW_VERSION:
        r[(*n)++] = hw_sample;
        stw_be_p(r + *n, mmi3g_ioc_variant(v->ioc));
        *n += 2;
        return true;
    case FKT_MOST_VERSION:
        memcpy(r, most_version, sizeof(most_version));
        *n = sizeof(most_version);
        return true;
    case FKT_DU_READ:
    case FKT_GW_READ:
        if (len < 2) {
            return false;
        }
        memcpy(r, p, 2);
        *n = 2;
        if (fkt == FKT_GW_READ && lduw_be_p(p) == GW_CONNECTED_HUC_BTHS) {
            r[(*n)++] = 0;
        }
        return true;
    case FKT_VOLTAGE:
        r[(*n)++] = MIN(lround(v->voltage * 10), 255);
        return true;
    case FKT_AMI:
        r[(*n)++] = 0;
        r[(*n)++] = v->ami;
        return true;
    }
    return false;
}

bool mmi3g_ioc_vehicle_fblock(MMI3GIOCVehicle *v, uint16_t *fkt, uint8_t op,
                              const uint8_t *p, unsigned len, uint8_t *r,
                              unsigned *n)
{
    if (*fkt == FKT_NOTIFICATION) {
        if (op != OP_SET || len < 5 || p[0] != NOTIFY_SET_FUNCTION) {
            return false;
        }
        *fkt = lduw_be_p(p + 3);
        v->ami_notify |= *fkt == FKT_AMI;
        return (*fkt == FKT_VOLTAGE || *fkt == FKT_AMI) &&
               fblock_status(v, *fkt, NULL, 0, r, n);
    }
    if (op == OP_GET) {
        return fblock_status(v, *fkt, p, len, r, n);
    }
    if (op == OP_SET || op == OP_SETGET) {
        *n = MIN(len, FBLOCK_DATA_MAX);
        memcpy(r, p, *n);
        return true;
    }
    return false;
}

uint8_t mmi3g_ioc_vehicle_ami(MMI3GIOCVehicle *v)
{
    return v->ami;
}

void mmi3g_ioc_vehicle_set_ami(MMI3GIOCVehicle *v, uint8_t code)
{
    uint8_t data[2] = { 0, code };
    MMI3GMostTel t = {
        .addr = 0x0100, .fblock = 0xfb, .inst = 1, .fkt = FKT_AMI,
        .op = OP_STATUS, .len = 2, .data = data,
    };

    if (code == v->ami) {
        return;
    }
    v->ami = code;
    if (v->ami_notify) {
        mmi3g_ioc_most_send(v->ioc, &t);
    }
}

static bool vehicle_sectors(uint8_t *sectors, const char *value)
{
    unsigned s[MMI3G_OPS_SECTORS];

    if (sscanf(value, "%u,%u,%u,%u", &s[0], &s[1], &s[2], &s[3]) !=
        MMI3G_OPS_SECTORS) {
        return false;
    }
    for (unsigned i = 0; i < MMI3G_OPS_SECTORS; i++) {
        sectors[i] = MIN(s[i], 0xff);
    }
    return true;
}

void mmi3g_ioc_vehicle_control(MMI3GIOCVehicle *v, const uint8_t *p,
                               unsigned n)
{
    g_autofree char *text = g_strndup((const char *)p, n);
    char *value = strchr(text, '=');
    double x;

    if (!value) {
        qemu_log_mask(LOG_GUEST_ERROR, "ioc: vehicle setting '%s'\n", text);
        return;
    }
    *value++ = 0;
    x = g_ascii_strtod(value, NULL);
    if (!strcmp(text, "speed")) {
        v->speed_kmh = MAX(x, 0);
    } else if (!strcmp(text, "reverse")) {
        v->reverse = x != 0;
    } else if (!strcmp(text, "ignition")) {
        v->ignition = x != 0;
    } else if (!strcmp(text, "key")) {
        v->key = x != 0;
    } else if (!strcmp(text, "temp")) {
        v->temp_c = x;
    } else if (!strcmp(text, "yaw")) {
        v->yaw_dps = x;
    } else if (!strcmp(text, "voltage")) {
        v->voltage = x;
    } else if (!strcmp(text, "rpm")) {
        v->rpm = MAX(x, 0);
    } else if (!strcmp(text, "light")) {
        v->light = x != 0;
    } else if (!strcmp(text, "fuel")) {
        v->low_fuel = x != 0;
    } else if (!strcmp(text, "ami")) {
        mmi3g_ioc_vehicle_set_ami(v, x);
    } else if (!strcmp(text, "opsfront")) {
        if (!vehicle_sectors(v->ops_front, value)) {
            goto bad;
        }
    } else if (!strcmp(text, "opsrear")) {
        if (!vehicle_sectors(v->ops_rear, value)) {
            goto bad;
        }
    } else {
bad:
        qemu_log_mask(LOG_GUEST_ERROR, "ioc: vehicle setting '%s'\n", text);
        return;
    }
    qemu_log_mask(LOG_UNIMP, "ioc: vehicle %s = %s\n", text, value);
    vehicle_most(v);
}

void mmi3g_ioc_vehicle_reset(MMI3GIOCVehicle *v)
{
    timer_del(v->timer);
    v->open = false;
    v->frames = 0;
    v->ami_notify = false;
    vehicle_most(v);
}

MMI3GIOCVehicle *mmi3g_ioc_vehicle_new(MMI3GIOC *ioc)
{
    MMI3GIOCVehicle *v = g_new0(MMI3GIOCVehicle, 1);

    v->ioc = ioc;
    v->timer = timer_new_ms(QEMU_CLOCK_VIRTUAL, vehicle_tick, v);
    v->ignition = true;
    v->key = true;
    v->temp_c = 50;
    v->voltage = 12.6;
    v->rpm = 750;
    memcpy(v->ops_rear, ops_rear_default, sizeof(v->ops_rear));
    return v;
}
