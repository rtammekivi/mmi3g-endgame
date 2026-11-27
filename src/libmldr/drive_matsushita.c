#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "mldr.h"

static const char name_init[22];
static const char name_ejectslot[27];
static const char name_setdvdspeed[29];
static const char name_status[24];
static const char name_checkmediumtype[33];

struct matsushita_mech {
    unsigned char b[6];
};

int drive_matsushita_initmech(struct mldr_iface *ifc);
int drive_matsushita_ejectslot(struct mldr_iface *ifc, int slot);
int drive_matsushita_selectslot(struct mldr_iface *ifc, int slot);
int drive_matsushita_closedoor(struct mldr_iface *ifc);
int drive_matsushita_retract(struct mldr_iface *ifc);
int drive_matsushita_load(struct mldr_iface *ifc);
int drive_matsushita_status(struct mldr_iface *ifc, struct mldr_event *ev);
static int drive_matsushita_setdvdspeed(struct mldr_iface *ifc, int slot, int *speed);

static void drive_matsushita_checksense(struct matsushita_status *ms, unsigned code, unsigned char *changed,
                                        unsigned debug, struct atapi_sense sense)
{
    unsigned char d = 0;

    if (ms != NULL) {
        drive_generic_checksensecode((struct mldr_status *)&ms->nslots, code, &d);
        if (changed != NULL)
            *changed = d;
    }
}

static int drive_matsushita_drivespeed_get(struct mldr_iface *ifc, int slot, int *speed)
{
    struct atapi_device *dev;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL && speed != NULL)
            ret = drive_generic_drivespeed_get((struct mldr_status *)&((struct matsushita_status *)dev->gen.priv)->nslots,
                                               slot, speed);
    }
    return ret;
}

static int drive_matsushita_mechstatus(struct atapi_device *dev, unsigned char *status, unsigned *code_out)
{
    int ret = 0;
    unsigned code = 0;
    unsigned char cdb[12];
    unsigned char buf[6];
    struct atapi_sense sense;

    if (dev != NULL) {
        memset(cdb, 0, sizeof cdb);
        memset(buf, 0, sizeof buf);
        memset(&sense, 0, sizeof sense);
        cdb[0] = 0xf4;
        cdb[7] = 0;
        cdb[8] = sizeof buf;
        ret = AtapiCtrlCmd(dev, &dev->fd, 1, cdb, sizeof cdb, buf, sizeof buf, NULL, sense.b);
        if (ret == 0) {
            if (status != NULL)
                memcpy(status, buf, sizeof buf);
            if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0)
                code = AtapiCtrlGetSenseErrorCode(sense);
            if (dev->gen.debug) {
                if (code != 0)
                    slogf(MLDR_SLOGC, 6, "libmldr:%s:: sense error(0x%08X)", __FUNCTION__, code);
            }
            if (code_out != NULL)
                *code_out = code;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

static int drive_matsushita_mechcmd(struct atapi_device *dev, unsigned char op, unsigned char slot,
                                    unsigned char *sense)
{
    unsigned char cdb[12];
    int ret = 0;

    if (dev != NULL && sense != NULL) {
        if (dev->gen.priv != NULL) {
            memset(cdb, 0, sizeof cdb);
            memset(sense, 0, 32);
            cdb[0] = 0xa6;
            cdb[1] = 1;
            cdb[4] = op;
            cdb[8] = slot;
            ret = AtapiCtrlCmd(dev, &dev->fd, 0, cdb, sizeof cdb, NULL, 0, NULL, sense);
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int drive_matsushita_initmech(struct mldr_iface *ifc)
{
    struct atapi_sense sense;
    struct atapi_device *dev;
    struct matsushita_status *ms;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            ms = dev->gen.priv;
            if (ms != NULL) {
                ret = drive_matsushita_mechcmd(dev, 15, ms->x1, sense.b);
                if (ret == 0) {
                    ms->x3e0 = 63;
                    memset(&ms->x3e4, 0, sizeof ms->x3e4);
                    clock_gettime(CLOCK_MONOTONIC, &ms->x3e4);
                    ms->x3dc = 6;
                    ms->state = 15;
                }
            }
        }
    }
    return ret;
}

int drive_matsushita_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg)
{
    struct drive_generic tmp;
    unsigned char mstat[6];
    unsigned code;
    int ret = MLDR_EINVAL;
    struct atapi_device *dev;
    struct drive_generic *gen;
    struct matsushita_status *ms;

    if (arg != NULL && ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            gen = &dev->gen;
            memset(gen, 0, sizeof *gen);
            memset(&tmp, 0, sizeof tmp);
            gen->priv = calloc(1, sizeof *ms);
            if (gen->priv != NULL) {
                memset(gen->priv, 0, sizeof *ms);
                ret = drive_generic_init(&tmp);
                if (ret == 0) {
                    code = 0;
                    ms = gen->priv;
                    gen->name = "MATSHITA";
                    gen->model = "any";
                    gen->type = 6;
                    gen->status = 2;
                    ret = drive_generic_initfn(gen);
                    gen->ops.load = drive_matsushita_load;
                    gen->ops.select_slot = drive_matsushita_selectslot;
                    gen->ops.eject_slot = drive_matsushita_ejectslot;
                    gen->ops.init_mechanism = drive_matsushita_initmech;
                    gen->ops.poll_drive = drive_matsushita_status;
                    gen->ops.retract = drive_matsushita_retract;
                    gen->ops.close_door = drive_matsushita_closedoor;
                    gen->ops.drivespeed_set = drive_matsushita_setdvdspeed;
                    gen->ops.drivespeed_get = drive_matsushita_drivespeed_get;
                    drive_generic_initdata(gen, (struct mldr_status *)&ms->nslots);
                    if (cfg != NULL) {
                        gen->debug = cfg->flags & 0xff00;
                        ms->debug = ms->x3ec = cfg->flags & 0xff00;
                    }
                    if (strstr(dev->info.product, "DVD-ROMYGFD1329A") != NULL)
                        ms->model = 0;
                    else
                        ms->model = 1;
                    ms->spd[1].valid = 1;
                    ms->spd[1].speed = 0;
                    ms->spd[1].tab[0].mode = 0;
                    ms->spd[1].tab[1].mode = 2;
                    if (ms->model == 1) {
                        ms->spd[2].valid = 1;
                        ms->spd[2].tab[0].mode = 3;
                        ms->spd[2].tab[1].mode = 3;
                        ms->spd[2].speed = 0;
                        ms->spd[2].tab[0].x4 = 1;
                        ms->spd[2].tab[1].x4 = 12;
                    }
                    if (ms->x3ec)
                        slogf(MLDR_SLOGC, 6, "libmldr:%s:: drive model(%d)", name_init, ms->model);
                    memset(mstat, 0, sizeof mstat);
                    ret = drive_matsushita_mechstatus(dev, mstat, &code);
                    if (ret == 0) {
                        if (code == 0x62800)
                            ret = drive_matsushita_mechstatus(dev, mstat, &code);
                        if (ret == 0 && (mstat[2] & 0x3f) != 0x3f && mstat[0] != 0x84) {
                            ret = drive_matsushita_initmech(ifc);
                            usleep(10000);
                        }
                    }
                }
            } else {
                ret = -1106;
            }
        }
    }
    return ret;
}

int drive_matsushita_ejectslot(struct mldr_iface *ifc, int slot)
{
    struct atapi_sense sense;
    unsigned code = 0;
    struct atapi_device *dev;
    struct matsushita_status *ms;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            if (slot <= dev->gen.type) {
                ms = dev->gen.priv;
                if (ms != NULL) {
                    ret = drive_matsushita_mechcmd(dev, 0, slot, sense.b);
                    if (ret == 0) {
                        ms->state = 18;
                        if (sense.b[13] != 0 || sense.b[12] != 0 || sense.b[2] != 0 || sense.b[0] != 0)
                            code = AtapiCtrlGetSenseErrorCode(sense);
                        if (dev->gen.debug) {
                            if (code != 0)
                                slogf(MLDR_SLOGC, 6, "libmldr:%s:: sense error(0x%08X)", name_ejectslot, code);
                        }
                    }
                }
            } else {
                ret = -1102;
            }
        }
    }
    return ret;
}

int drive_matsushita_selectslot(struct mldr_iface *ifc, int slot)
{
    struct atapi_sense sense;
    unsigned char op;
    struct atapi_device *dev;
    struct matsushita_status *ms;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            if (slot >= 1 && slot <= 6) {
                ms = dev->gen.priv;
                if (ms != NULL) {
                    op = 3;
                    if (ms->slot[slot - 1] == 1)
                        op = 2;
                    ret = drive_matsushita_mechcmd(dev, op, slot, sense.b);
                    if (ret == 0) {
                        if (ms->slot[slot - 1] == 1) {
                            ms->state = 2;
                        } else {
                            ms->state = 3;
                            if (slot != ms->x1 && ms->xf4 == 2)
                                ms->x8 = 2;
                        }
                    }
                }
            } else {
                ret = -1102;
            }
        }
    }
    return ret;
}

int drive_matsushita_closedoor(struct mldr_iface *ifc)
{
    struct atapi_sense sense;
    struct atapi_device *dev;
    struct matsushita_status *ms;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            ms = dev->gen.priv;
            if (ms != NULL) {
                ret = drive_matsushita_mechcmd(dev, 2, ms->x1, sense.b);
                if (ret == 0)
                    ms->state = 17;
            }
        }
    }
    return ret;
}

int drive_matsushita_retract(struct mldr_iface *ifc)
{
    struct atapi_sense sense;
    struct atapi_device *dev;
    struct matsushita_status *ms;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            ms = dev->gen.priv;
            if (ms != NULL) {
                ret = drive_matsushita_mechcmd(dev, 2, ms->x1, sense.b);
                if (ret == 0)
                    ms->state = 0;
            }
        }
    }
    return ret;
}

int drive_matsushita_load(struct mldr_iface *ifc)
{
    struct atapi_sense sense;
    struct atapi_device *dev;
    struct matsushita_status *ms;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            ms = dev->gen.priv;
            if (ms != NULL) {
                ret = drive_matsushita_mechcmd(dev, 1, ms->x1, sense.b);
                if (ret == 0)
                    ms->state = 0;
            }
        }
    }
    return ret;
}

static __inline__ int drive_matsushita_setdvdspeed_cmd(struct atapi_device *dev, unsigned *err, unsigned char v)
{
    int r = AtapiCtrlOpSendCmdOneByteData(dev, &dev->fd, err, 0xf2, v, 2);

    if (dev->gen.debug)
        slogf(MLDR_SLOGC, 6, "libmldr:%s:: result (%d) sense error(0x%08X)", name_setdvdspeed, r, *err);
    return r;
}

static int drive_matsushita_setdvdspeed(struct mldr_iface *ifc, int slot, int *speed)
{
    struct atapi_device *dev;
    struct matsushita_status *ms;
    unsigned err;
    int ret = MLDR_EINVAL;

    if (ifc != NULL && speed != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            ms = dev->gen.priv;
            if (ms != NULL) {
                err = 0;
                ret = 0;
                if (ms->spd[slot].valid) {
                    if (ms->x2c == 1 || ms->x2c == 2) {
                        if (slot == 1) {
                            unsigned char m = ms->spd[slot].tab[*speed].mode;

                            ret = drive_matsushita_setdvdspeed_cmd(dev, &err, slot << m);
                        } else if (slot == 2) {
                            ret = AtapiCtrlOpSetCdSpeed(dev, &dev->fd, &err, ms->spd[slot].tab[*speed].x4);
                        } else {
                            ret = 48;
                        }
                    }
                    if (ret == 0)
                        ms->spd[slot].speed = *speed;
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

static __inline__ void drive_matsushita_checkmediumtype(struct mldr_iface *ifc, struct mldr_event *ev,
                                                        struct matsushita_status *ms, struct matsushita_mech m,
                                                        unsigned char *present, unsigned debug)
{
    unsigned char slotbits = m.b[2] & 0x3f;
    unsigned char sb = slotbits;
    unsigned char vb = m.b[3];
    unsigned char mech = m.b[0];
    int cur = m.b[1];
    int door = m.b[4] & 1;
    int tray = m.b[4] & 2;
    int any = 0;
    unsigned char i;
    int state;

    if (ms != NULL) {
        for (i = 0; i < ms->nslots; i++) {
            if (sb & 1) {
                if (vb & 1) {
                    ms->slot[i] = 1;
                    any = 1;
                } else {
                    ms->slot[i] = 2;
                }
            } else {
                ms->slot[i] = 0;
            }
            sb >>= 1;
            vb >>= 1;
        }
        if (ms->last_sense == 0x23a00) {
            if (ms->xf8 != 6) {
                if (mech != 0x83)
                    ms->xf8 = 6;
            }
            if (cur != 0 && ms->slot[cur - 1] == 1) {
                if (ms->xf4 == 1 && ms->xf8 == 5) {
                    ms->xf8 = 2;
                    drive_generic_emitevent(ifc, ev, (struct mldr_status *)&ms->nslots, 1);
                }
                ms->xf0 = 3;
            } else if (ms->xf8 == 6 && ms->xf0 != 2) {
                ms->xf0 = 2;
            }
        }
        if (ms->x3dc != 0 && ms->xf8 == 6) {
            if (slotbits != 0x3f && ms->x3e0 != slotbits) {
                ms->x3dc--;
                ms->x3e0 = slotbits;
                ms->xf8 = 1;
            } else {
                struct timespec ts = { 0, 0 };

                if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
                    if (ts.tv_sec - ms->x3e4.tv_sec <= 3)
                        ms->xf8 = 1;
                    else
                        ms->x3dc = 0;
                }
            }
        }
        ms->xf4 = door ? 1 : 2;
        if (present != NULL) {
            if ((mech >= 1 && mech <= 111) || mech == 114)
                *present = 1;
            else
                *present = 0;
        }
        state = ms->state;
        switch (mech) {
        case 131:
            if ((ms->x0 == 113 && (state == 2 || state == 17)) || ms->x0 == 130) {
                ms->xf8 = 2;
                ms->xf0 = 0;
            } else if ((ms->x0 == 112 || ms->x0 == 113 || ms->x0 == 116) && ms->x1 == cur
                       && (state != 2 && state != 17)) {
                ms->xf8 = 2;
                ms->xf0 = 0;
            } else if (state == 2 || (state == 3 && (ms->x1 != cur || ms->x8 == 2))) {
                ms->xf8 = 4;
                ms->xf0 = 0;
            } else if (state == 15) {
                ms->xf8 = 1;
            } else if (state == 17) {
                ms->xf8 = 5;
            }
            ms->state = 18;
            ms->x8 = 18;
            break;
        case 117:
            if (any == 1 && ms->x1 != 0 && ms->slot[ms->x1 - 1] == 1)
                ms->xf0 = 3;
            break;
        case 130:
            ms->xf8 = 3;
            ms->xf0 = 0;
            break;
        case 129:
            ms->xf8 = 2;
            break;
        case 113:
            ms->xf0 = 5;
            break;
        case 116:
            ms->xf0 = 2;
            break;
        case 128:
            ms->xf0 = 6;
            ms->x10c = 2;
            break;
        case 144:
            ms->xf8 = 0;
            ms->xf0 = 6;
            ms->x10c = 1;
            break;
        case 0:
            if (state == 0 && ms->xf8 != 2) {
                ms->xf8 = 2;
                ms->state = 18;
                ms->x8 = 18;
            }
            break;
        }
        if (tray) {
            ms->xf0 = 6;
            ms->x10c = 5;
        }
        ms->x0 = mech;
        ms->x1 = cur;
        if (debug)
            slogf(MLDR_SLOGC, 6,
                  "libmldr:%s::MediumType(%d,0x%02x),currSlot(%d),Door(%d),SlotBit(0x%02x),ValidBit(0x%02x),"
                  "DiscStatus(%d),MechStat(%d),LoadType(%d)",
                  name_checkmediumtype, mech, mech, cur, door, m.b[3], m.b[2], ms->xf0, ms->xf8, state);
    }
}

int drive_matsushita_status(struct mldr_iface *ifc, struct mldr_event *ev)
{
    int ret = MLDR_EINVAL;
    unsigned err = 0;
    unsigned char present = 0;
    int prev = 0;
    struct atapi_sense sense;
    struct atapi_device *dev;
    struct matsushita_status *ms;

    if (ifc != NULL && ev != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            ms = dev->gen.priv;
            ret = 0;
            if (ms != NULL) {
                if (ms->x2c != 0) {
                    present = 1;
                    prev = 1;
                }
                memset(&sense, 0, sizeof sense);
                ret = AtapiCtrlOpTestUnitReady(dev, &dev->fd, &err, sense.b);
                if (ret == 0) {
                    if (err == 0) {
                        memset(&sense, 0, sizeof sense);
                        ret = AtapiCtrlOpRequestSense(dev, &dev->fd, &err, sense.b);
                    }
                    if (ret == 0) {
                        if (err != 0x62900) {
                            if (ms->model == 0) {
                                if (sense.b[18] == 1) {
                                    err = 0x43e01;
                                    ms->xfc = 4;
                                    ms->x100 = 76;
                                } else {
                                    ms->xfc = 1;
                                    ms->x100 = 0x80000000;
                                }
                            } else if (ms->model == 1) {
                                unsigned char tmp[16];

                                memcpy(tmp, &ms->xfc, sizeof tmp);
                                if (sense.b[19] == 1) {
                                    ms->xfc = sense.b[19];
                                    ms->x100 = (signed char)sense.b[18];
                                } else if (sense.b[19] == 2) {
                                    err = 0x43e01;
                                    ms->xfc = 4;
                                    ms->x100 = (signed char)sense.b[18];
                                } else {
                                    ms->xfc = 0;
                                    ms->x100 = 0x80000000;
                                }
                                if (ms->x3ec && memcmp(tmp, &ms->xfc, sizeof tmp) != 0)
                                    slogf(MLDR_SLOGC, 6, "libmldr:%s:: temp_sense_code(0x%02x)", name_status,
                                          sense.b[18]);
                            }
                        }
                        if (err != 0x62900) {
                            struct matsushita_mech mstat;
                            unsigned char changed = ret;
                            int skip = 0;
                            unsigned code = ret;

                            drive_matsushita_checksense(ms, err, &changed, dev->gen.debug, sense);
                            ret = drive_matsushita_mechstatus(dev, mstat.b, &code);
                            if (ret == 0 && (code == 0x62800 || code == 0x62900 || code == 0x63f0f || code == 0x63f10
                                             || code == 0x44400)) {
                                drive_matsushita_checksense(ms, code, &changed, dev->gen.debug, sense);
                                ret = drive_matsushita_mechstatus(dev, mstat.b, &code);
                                if (code == 0x62800 || code == 0x62900 || code == 0x63f0f || code == 0x63f10
                                    || code == 0x44400) {
                                    slogf(MLDR_SLOGC, 6, "libmldr:%s::Unrecoverable mechanism status, skip_analysis",
                                          name_status);
                                    mstat.b[0] = 0xff;
                                }
                            }
                            if (ms->model == 1 && mstat.b[0] == 0xff) {
                                skip = 1;
                                if (dev->gen.debug)
                                    slogf(MLDR_SLOGC, 6, "libmldr:%s::MediumType(%d,0x%02x),skip_analysis",
                                          name_status, mstat.b[0], mstat.b[0]);
                            }
                            if (ret == 0 && skip != 1) {
                                drive_matsushita_checkmediumtype(ifc, ev, ms, mstat, &present, dev->gen.debug);
                                if (present != prev) {
                                    if (present != 0 && err == 0) {
                                        ret = drive_generic_detectmediatype(ifc, (struct mldr_status *)&ms->nslots);
                                        if (ms->spd[ms->x2c].speed == 1) {
                                            int sp[13];

                                            memset(sp, 0, sizeof sp);
                                            sp[0] = ms->spd[ms->x2c].speed;
                                            drive_matsushita_setdvdspeed(ifc, ms->x2c, sp);
                                        }
                                    } else {
                                        if (changed)
                                            ms->x2c = 0;
                                        memset(ms->bca, 0, sizeof ms->bca);
                                    }
                                }
                                if (ms->model == 1 && (mstat.b[2] & 0x3f) != 0 && mstat.b[3] == 0 && ms->xf4 == 2
                                    && ms->xf8 == 6) {
                                    if (ms->x3e1 == 0) {
                                        struct atapi_sense s2;

                                        drive_matsushita_mechcmd(dev, 2, 0, s2.b);
                                        ms->x3e1 = 1;
                                    }
                                } else {
                                    ms->x3e1 = 0;
                                }
                            }
                        }
                        if (ret == 0)
                            ret = drive_generic_genevent(ifc, ev, (struct mldr_status *)&ms->nslots);
                    }
                }
            }
        }
    }
    return ret;
}

static const char name_init[22] = "drive_matsushita_init";
static const char name_ejectslot[27] = "drive_matsushita_ejectslot";
static const char name_setdvdspeed[29] = "drive_matsushita_setdvdspeed";
static const char name_status[24] = "drive_matsushita_status";
static const char name_checkmediumtype[33] = "drive_matsushita_checkmediumtype";
