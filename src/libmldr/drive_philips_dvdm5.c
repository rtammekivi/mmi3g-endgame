#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mldr.h"

static const char name_loaderpos[30];

int drive_philips_dvdm5_status(struct mldr_iface *ifc, struct mldr_event *ev);

static __inline__ void drive_philips_dvdm5_setup(struct mldr_iface *ifc)
{
    struct atapi_device *dev;
    unsigned char cdb[12];

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL && dev->gen.priv != NULL) {
            memset(cdb, 0, sizeof cdb);
            cdb[0] = 0xfb;
            cdb[2] = 0x55;
            cdb[3] = 7;
            cdb[4] = 2;
            AtapiCtrlOpSendPreparedCmd(dev, &dev->fd, NULL, cdb);
            memset(cdb, 0, sizeof cdb);
            cdb[0] = 0xfb;
            cdb[2] = 0x55;
            cdb[3] = 5;
            AtapiCtrlOpSendPreparedCmd(dev, &dev->fd, NULL, cdb);
            asm ("" : : "r" (cdb));
        }
    }
}

int drive_philips_dvdm5_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg)
{
    struct drive_generic tmp;
    int ret;
    struct atapi_device *dev;
    struct drive_generic *gen;
    struct mldr_status_alt *st;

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
                    gen->name = "PLDS";
                    gen->status = 1;
                    gen->model = "DVD-M5";
                    ret = drive_generic_initfn(gen);
                    gen->ops.poll_drive = drive_philips_dvdm5_status;
                    drive_generic_initdata(gen, (struct mldr_status *)st);
                    st->x1 = 1;
                    if (cfg != NULL) {
                        gen->debug = cfg->flags & 0xff00;
                        st->debug = st->x3cc = cfg->flags & 0xff00;
                    }
                    drive_philips_dvdm5_setup(ifc);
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

static __inline__ int drive_philips_dvdm5_loaderpos(struct mldr_iface *ifc, int preserve, unsigned *sense_out)
{
    struct atapi_device *dev;
    struct mldr_status_alt *st;
    unsigned char cdb[12];
    unsigned char data[10];
    unsigned sense = 0;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            st = dev->gen.priv;
            if (st != NULL) {
                memset(cdb, 0, sizeof cdb);
                memset(data, 0, sizeof data);
                cdb[0] = 0xfc;
                cdb[2] = 0x55;
                cdb[3] = 2;
                cdb[5] = sizeof data;
                ret = AtapiCtrlOpSendPreparedCmdDataOut(dev, &dev->fd, &sense, cdb, data, sizeof data);
                if (ret == 0 && sense == 0) {
                    switch (data[1]) {
                    case 1:
                        sense = 0x20400;
                        break;
                    case 2:
                        sense = 0x23a00;
                        break;
                    case 3:
                        if (!preserve)
                            sense = 0;
                        else
                            sense = *sense_out;
                        break;
                    case 5:
                        sense = 0x20402;
                        break;
                    case 16:
                    case 17:
                    case 18:
                    case 19:
                    case 20:
                        sense = 0x20401;
                        break;
                    case 128:
                    case 129:
                    case 130:
                    case 131:
                        sense = 0x45300;
                        break;
                    }
                    if (dev->gen.debug)
                        slogf(MLDR_SLOGC, 6, "libmldr:%s:: loader_data(0x%02x), dwSense (0x%08x), bPreserve(%d)",
                              name_loaderpos, data[1], sense, preserve);
                    if (sense_out != NULL)
                        *sense_out = sense;
                }
            }
        }
    }
    return ret;
}

static __inline__ void drive_philips_dvdm5_sense(struct mldr_iface *ifc, struct mldr_status_alt *st, unsigned err,
                                                 struct atapi_sense sense, unsigned char *changed)
{
    unsigned char d = 0;
    unsigned code = err;
    int preserve = 0;

    if (st != NULL) {
        if (code >= 0x40901 && code <= 0x40903)
            preserve = 1;
        drive_philips_dvdm5_loaderpos(ifc, preserve, &code);
        drive_generic_checksensecode((struct mldr_status *)st, code, &d);
        if (code != 0x23e00)
            st->x3d4 = 0;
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
        case 0x40901:
        case 0x40902:
        case 0x40903:
            if (changed != NULL)
                *changed = 1;
            st->slot[st->x1 - 1] = 1;
            st->xf8 = 6;
            st->xf0 = 4;
            st->x2c = 3;
            break;
        }
        if (changed != NULL)
            *changed = d;
    }
}

static __inline__ int drive_philips_dvdm5_temperature(struct mldr_iface *ifc, unsigned char *temp)
{
    struct atapi_device *dev;
    struct mldr_status_alt *st;
    unsigned char cdb[12];
    unsigned char data[10];
    unsigned err = 0;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            st = dev->gen.priv;
            if (st != NULL) {
                memset(cdb, 0, sizeof cdb);
                memset(data, 0, sizeof data);
                cdb[0] = 0xfc;
                cdb[2] = 0x55;
                cdb[3] = 1;
                cdb[5] = sizeof data;
                ret = AtapiCtrlOpSendPreparedCmdDataOut(dev, &dev->fd, &err, cdb, data, sizeof data);
                if (ret == 0 && err == 0)
                    *temp = data[1];
            }
        }
    }
    return ret;
}

static __inline__ void drive_philips_dvdm5_temp(struct mldr_status_alt *st, unsigned char *temp, unsigned *err)
{
    if (*temp < 50) {
        st->xfc = 0;
        st->x100 = 0x80000000;
    } else if (*temp <= 90) {
        st->xfc = 1;
        st->x100 = *temp;
    } else {
        *err = 0x43e01;
        st->xfc = 4;
        st->x100 = 91;
    }
}

int drive_philips_dvdm5_status(struct mldr_iface *ifc, struct mldr_event *ev)
{
    int ret = MLDR_EINVAL;
    unsigned err = 0;
    unsigned char prev;
    unsigned char present = 0;
    unsigned char open = 0;
    struct atapi_sense sense;
    unsigned char changed;
    unsigned char temp;
    struct atapi_device *dev;
    struct mldr_status_alt *st;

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
                if (ret == 0) {
                    changed = 0;
                    temp = 0;
                    st->xf4 = open ? 1 : 2;
                    drive_philips_dvdm5_sense(ifc, st, err, sense, &changed);
                    if (present != prev) {
                        if (present != 0 && err == 0) {
                            drive_generic_detectmediatype(ifc, (struct mldr_status *)st);
                        } else {
                            if (changed)
                                st->x2c = 0;
                            memset(st->bca, 0, sizeof st->bca);
                        }
                    }
                    if (ev->x2c != st->x2c && st->x2c != 0)
                        st->slot[0] = 1;
                    ret = drive_philips_dvdm5_temperature(ifc, &temp);
                    if (ret == 0 && err == 0) {
                        drive_philips_dvdm5_temp(st, &temp, &err);
                        if (st->x10c == 0 && err != 0)
                            drive_generic_checksensecode((struct mldr_status *)st, err, NULL);
                    }
                    ret = drive_generic_genevent(ifc, ev, (struct mldr_status *)st);
                }
            }
        }
    }
    return ret;
}

static const char name_loaderpos[30] = "drive_philips_dvdm5_loaderpos";
