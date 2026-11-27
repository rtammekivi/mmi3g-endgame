#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mldr.h"

static const short temp_dv05[256] = {
    1280, 1270, 1240, 1220, 1200, 1180, 1160, 1150, 1130, 1110, 1100, 1080,
    1070, 1060, 1050, 1040, 1020, 1010, 1000, 990, 980, 970, 950, 940,
    930, 920, 910, 900, 890, 880, 880, 870, 860, 850, 840, 830,
    820, 810, 810, 800, 790, 790, 780, 770, 770, 760, 750, 750,
    740, 740, 730, 730, 720, 720, 710, 710, 700, 700, 690, 680,
    680, 670, 670, 670, 660, 660, 650, 650, 640, 640, 630, 630,
    630, 620, 620, 610, 610, 600, 600, 590, 590, 590, 580, 580,
    570, 570, 570, 560, 560, 550, 550, 550, 540, 540, 540, 530,
    530, 520, 520, 520, 510, 510, 510, 500, 500, 500, 490, 490,
    480, 480, 480, 470, 470, 470, 460, 460, 460, 450, 450, 450,
    440, 440, 440, 430, 430, 430, 420, 420, 420, 410, 410, 410,
    400, 400, 400, 390, 390, 390, 380, 380, 380, 380, 370, 370,
    370, 360, 360, 360, 350, 350, 350, 340, 340, 340, 330, 330,
    330, 320, 320, 320, 310, 310, 310, 300, 300, 300, 290, 290,
    290, 280, 280, 280, 270, 270, 270, 260, 260, 260, 250, 250,
    250, 240, 240, 240, 230, 230, 230, 220, 220, 220, 210, 210,
    200, 200, 200, 190, 190, 190, 180, 180, 180, 170, 170, 160,
    160, 160, 150, 150, 140, 140, 140, 130, 130, 120, 120, 110,
    110, 110, 100, 100, 90, 90, 80, 80, 70, 70, 60, 60,
    50, 50, 50, 40, 30, 30, 20, 10, 10, 0, 0, -10,
    -20, -20, -30, -40, -40, -50, -60, -70, -70, -80, -90, -100,
    -110, -120, -130, -140,
};

static const short temp_dv04f[256] = {
    1160, 1150, 1130, 1120, 1100, 1080, 1070, 1060, 1040, 1030, 1020, 1010,
    990, 980, 970, 960, 950, 940, 930, 920, 910, 900, 890, 880,
    880, 870, 860, 850, 850, 840, 830, 820, 820, 810, 800, 800,
    790, 780, 780, 770, 770, 760, 750, 750, 740, 740, 730, 720,
    720, 710, 710, 700, 700, 690, 690, 680, 680, 670, 670, 660,
    660, 650, 650, 640, 640, 640, 630, 630, 620, 620, 610, 610,
    610, 600, 600, 590, 590, 590, 580, 580, 580, 570, 570, 560,
    560, 560, 550, 550, 550, 540, 540, 530, 530, 530, 520, 520,
    520, 510, 510, 500, 500, 500, 490, 490, 490, 480, 480, 480,
    470, 470, 460, 460, 460, 450, 450, 450, 440, 440, 440, 430,
    430, 430, 420, 420, 420, 410, 410, 410, 400, 400, 400, 390,
    390, 390, 380, 380, 380, 380, 370, 370, 370, 360, 360, 360,
    350, 350, 350, 340, 340, 340, 330, 330, 330, 330, 320, 320,
    320, 310, 310, 310, 300, 300, 300, 290, 290, 290, 280, 280,
    280, 270, 270, 270, 260, 260, 260, 250, 250, 250, 240, 240,
    230, 230, 230, 220, 220, 220, 210, 210, 210, 200, 200, 200,
    190, 190, 180, 180, 180, 170, 170, 160, 160, 160, 150, 150,
    140, 140, 140, 130, 130, 120, 120, 110, 110, 100, 100, 90,
    90, 90, 80, 80, 70, 70, 60, 50, 50, 40, 40, 30,
    30, 20, 20, 10, 0, -10, -10, -20, -30, -30, -40, -50,
    -60, -60, -70, -80, -90, -100, -110, -120, -130, -140, -150, -160,
    -160, -170, -180, -190,
};

static const short temp_dv04[256] = {
    1160, 1150, 1130, 1120, 1100, 1080, 1070, 1060, 1040, 1030, 1020, 1010,
    990, 980, 970, 960, 950, 940, 930, 920, 910, 900, 890, 880,
    880, 870, 860, 850, 850, 840, 830, 820, 820, 810, 800, 800,
    790, 780, 780, 770, 770, 760, 750, 750, 740, 740, 730, 720,
    720, 710, 710, 700, 700, 690, 690, 680, 680, 670, 670, 660,
    660, 650, 650, 640, 640, 640, 630, 630, 620, 620, 610, 610,
    610, 600, 600, 590, 590, 590, 580, 580, 580, 570, 570, 560,
    560, 560, 550, 550, 550, 540, 540, 530, 530, 530, 520, 520,
    520, 510, 510, 500, 500, 500, 490, 490, 490, 480, 480, 480,
    470, 470, 460, 460, 460, 450, 450, 450, 440, 440, 440, 430,
    430, 430, 420, 420, 420, 410, 410, 410, 400, 400, 400, 390,
    390, 390, 380, 380, 380, 380, 370, 370, 370, 360, 360, 360,
    350, 350, 350, 340, 340, 340, 330, 330, 330, 330, 320, 320,
    320, 310, 310, 310, 300, 300, 300, 290, 290, 290, 280, 280,
    280, 270, 270, 270, 260, 260, 260, 250, 250, 250, 240, 240,
    230, 230, 230, 220, 220, 220, 210, 210, 210, 200, 200, 200,
    190, 190, 180, 180, 180, 170, 170, 160, 160, 160, 150, 150,
    140, 140, 140, 130, 130, 120, 120, 110, 110, 100, 100, 90,
    90, 90, 80, 80, 70, 70, 60, 50, 50, 40, 40, 30,
    30, 20, 20, 10, 0, -10, -10, -20, -30, -30, -40, -50,
    -60, -60, -70, -80, -90, -100, -110, -120, -130, -140, -150, -160,
    -160, -170, -180, -190,
};

static const char name_status[21];

int drive_fujitsu_status(struct mldr_iface *ifc, struct mldr_event *ev);
static int drive_fujitsu_drivespeed_set(struct mldr_iface *ifc, int slot, int *speed);
static int drive_fujitsu_drivespeed_get(struct mldr_iface *ifc, int slot, int *speed);

int drive_fujitsu_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg)
{
    struct drive_generic tmp;
    int ret;
    struct atapi_device *dev;
    struct drive_generic *gen;
    struct mldr_status *st;

    if (arg != NULL && ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            gen = &dev->gen;
            memset(gen, 0, sizeof *gen);
            memset(&tmp, 0, sizeof tmp);
            gen->priv = calloc(1, sizeof *st);
            ret = -1106;
            if (gen->priv != NULL) {
                memset(gen->priv, 0, sizeof *st);
                ret = drive_generic_init(&tmp);
                if (ret == 0) {
                    st = gen->priv;
                    gen->type = 1;
                    gen->name = "FJ-TEN  ";
                    gen->status = 1;
                    gen->model = "any";
                    ret = drive_generic_initfn(gen);
                    gen->ops.poll_drive = drive_fujitsu_status;
                    gen->ops.drivespeed_set = drive_fujitsu_drivespeed_set;
                    gen->ops.drivespeed_get = drive_fujitsu_drivespeed_get;
                    drive_generic_initdata(gen, st);
                    st->x1 = 1;
                    if (cfg != NULL) {
                        gen->debug = cfg->flags & 0xff00;
                        st->debug = st->x3dc = cfg->flags & 0xff00;
                    }
                    if (strstr(dev->info.product, "DV-05FT2") != NULL)
                        st->model = 6;
                    else if (strstr(dev->info.product, "DV-05B3F") != NULL)
                        st->model = 5;
                    else if (strstr(dev->info.product, "DV-05B3") != NULL)
                        st->model = 4;
                    else if (strstr(dev->info.product, "DV-05") != NULL)
                        st->model = 3;
                    else if (strstr(dev->info.product, "DV-04FEAT1") != NULL
                             || strstr(dev->info.product, "DV-04FT1") != NULL)
                        st->model = 2;
                    else if (strstr(dev->info.product, "DV-04") != NULL)
                        st->model = 1;
                    else
                        st->model = 0;
                    st->spd[1].valid = 1;
                    st->spd[1].tab[0].mode = 1;
                    st->spd[1].speed = 0;
                    st->spd[1].tab[1].mode = 2;
                    st->spd[2].valid = 1;
                    st->spd[2].tab[0].mode = 1;
                    st->spd[2].speed = 0;
                    st->spd[2].tab[1].mode = 2;
                    if (st->x3dc)
                        slogf(MLDR_SLOGC, 6, "libmldr:%s:: drive model(%d)", __FUNCTION__, st->model);
                }
            }
        } else {
            ret = MLDR_EINVAL;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

static int drive_fujitsu_temperature(struct mldr_status *st, unsigned char raw)
{
    int t = 0x80000000;

    if (st != NULL) {
        if (raw != 0) {
            switch (st->model) {
            case 1:
                t = (short)(temp_dv04[raw] / 10);
                break;
            case 2:
                t = (short)(temp_dv04f[raw] / 10);
                break;
            case 3:
                t = (short)(temp_dv05[raw] / 10);
                break;
            case 4:
            case 5:
            case 6:
                t = (signed char)raw;
                break;
            }
        }
    }
    return t;
}

static int drive_fujitsu_drivespeed_set(struct mldr_iface *ifc, int slot, int *speed)
{
    struct atapi_device *dev;
    struct mldr_status *st;
    unsigned err;
    unsigned char mode;
    int ret = MLDR_EINVAL;

    if (ifc != NULL && speed != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            st = dev->gen.priv;
            if (st != NULL) {
                err = 0;
                ret = 0;
                if (st->spd[slot].valid) {
                    if (st->x2c == 1 || st->x2c == 2) {
                        switch (st->spd[slot].tab[*speed].mode) {
                        case 0:
                            mode = 2;
                            break;
                        case 2:
                            mode = 1;
                            break;
                        default:
                            mode = 0;
                            break;
                        }
                        ret = AtapiCtrlOpSendCmdOneByteData(dev, &dev->fd, &err, 0xea, mode, 0);
                    }
                    if (ret == 0)
                        st->spd[slot].speed = *speed;
                } else {
                    ret = 48;
                }
                if (err != 0)
                    ret = -1200;
            }
        }
    }
    return ret;
}

static __inline__ void drive_fujitsu_sense(struct mldr_status *st, unsigned code, struct atapi_sense sense,
                                           unsigned char *changed)
{
    unsigned char d = 0;

    if (st != NULL) {
        drive_generic_checksensecode(st, code, &d);
        if (code != 0x23e00)
            st->x3d0 = 0;
        switch (code) {
        case 0x20400:
        case 0x65380:
            st->slot[st->x1 - 1] = 1;
            break;
        case 0x23a00:
            st->slot[st->x1 - 1] = 2;
            st->xf8 = 6;
            st->xf0 = 2;
            break;
        case 0x23e00:
            d = 0;
            if (st->x3d0 == 0) {
                st->x3d0 = 1;
                clock_gettime(CLOCK_MONOTONIC, &st->x3d4);
            } else if (st->x2c != 3) {
                struct timespec ts = { 0, 0 };

                if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0 && ts.tv_sec - st->x3d4.tv_sec > 15) {
                    st->xf8 = 6;
                    st->xf0 = 4;
                    st->x2c = 3;
                }
            }
            break;
        }
        if (sense.b[19] == 1) {
            st->xfc = 1;
            st->x100 = drive_fujitsu_temperature(st, sense.b[18]);
        } else if (sense.b[19] == 2) {
            st->xfc = 4;
            st->x100 = drive_fujitsu_temperature(st, sense.b[18]);
        } else {
            st->xfc = 0;
            st->x100 = 0x80000000;
        }
        if (changed != NULL)
            *changed = d;
    }
}

int drive_fujitsu_status(struct mldr_iface *ifc, struct mldr_event *ev)
{
    int ret = MLDR_EINVAL;
    unsigned err = 0;
    unsigned char prev;
    unsigned char present = 0;
    unsigned char open = 0;
    struct atapi_sense sense;
    unsigned char changed;
    struct atapi_device *dev;
    struct mldr_status *st;

    if (ifc != NULL && ev != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            st = dev->gen.priv;
            if (st != NULL) {
                if (ev->x2c != 0)
                    present = 1;
                prev = present;
                memset(&sense, 0, sizeof sense);
                ret = AtapiCtrlOpTestUnitReady(dev, &dev->fd, &err, sense.b);
                if (ret != 0)
                    return ret;
                if (err == 0) {
                    memset(&sense, 0, sizeof sense);
                    ret = AtapiCtrlOpRequestSense(dev, &dev->fd, &err, sense.b);
                }
                if (err != 0x62900)
                    ret = AtapiCtrlOpMediaStatus(dev, &dev->fd, &present, &open, NULL);
                if (ret != 0)
                    return ret;
                changed = 0;
                st->xf4 = open ? 1 : 2;
                drive_fujitsu_sense(st, err, sense, &changed);
                if (present != prev) {
                    if (present != 0 && err == 0) {
                        drive_generic_detectmediatype(ifc, st);
                        if (st->spd[st->x2c].speed == 1) {
                            int speed[13];

                            memset(speed, 0, sizeof speed);
                            speed[0] = st->spd[st->x2c].speed;
                            drive_fujitsu_drivespeed_set(ifc, st->x2c, speed);
                        }
                    } else {
                        if (changed)
                            st->x2c = 0;
                        memset(st->bca, 0, sizeof st->bca);
                    }
                }
                if (ev->x2c != st->x2c) {
                    if (st->x2c != 0)
                        st->slot[0] = 1;
                } else if (err == 0x23e00) {
                    st->slot[0] = 1;
                }
                if (dev->gen.debug)
                    slogf(MLDR_SLOGC, 6, "libmldr:%s:: disc_type(%d),door(%d),medium_present(%d),slot_status(%d)",
                          name_status, st->x2c, open, present, st->slot[0]);
                ret = drive_generic_genevent(ifc, ev, st);
            }
        }
    }
    return ret;
}

static int drive_fujitsu_drivespeed_get(struct mldr_iface *ifc, int slot, int *speed)
{
    struct atapi_device *dev;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL && speed != NULL)
            ret = drive_generic_drivespeed_get(dev->gen.priv, slot, speed);
    }
    return ret;
}

static const char name_status[21] = "drive_fujitsu_status";
