#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mldr.h"

int drive_shinwa_status(struct mldr_iface *ifc, struct mldr_event *ev);

int drive_shinwa_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg)
{
    struct drive_generic tmp;
    int ret = MLDR_EINVAL;
    struct atapi_device *dev;
    struct drive_generic *gen;
    struct mldr_status_alt *st;

    if (arg != NULL && ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            gen = &dev->gen;
            memset(gen, 0, sizeof *gen);
            memset(&tmp, 0, sizeof tmp);
            ret = -1106;
            gen->priv = calloc(1, sizeof *st);
            if (gen->priv != NULL) {
                memset(gen->priv, 0, sizeof *st);
                ret = drive_generic_init(&tmp);
                if (ret == 0) {
                    st = gen->priv;
                    gen->type = 1;
                    gen->name = "Shinwa";
                    gen->status = 1;
                    gen->model = "any";
                    ret = drive_generic_initfn(gen);
                    gen->ops.poll_drive = drive_shinwa_status;
                    drive_generic_initdata(gen, (struct mldr_status *)st);
                    st->x1 = 1;
                    if (cfg != NULL) {
                        gen->debug = cfg->flags & 0xff00;
                        st->debug = st->x3cc = cfg->flags & 0xff00;
                    }
                }
            }
        }
    }
    return ret;
}

static __inline__ void drive_shinwa_sense(struct mldr_status_alt *st, unsigned code, struct atapi_sense sense,
                                          unsigned char *changed)
{
    unsigned char d = 0;

    if (st != NULL) {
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
        case 0x23e00:
            d = 0;
            if (st->x3d4 == 0) {
                st->x3d4 = 1;
                clock_gettime(CLOCK_MONOTONIC, &st->x3d8);
            } else if (st->x2c != 3) {
                struct timespec ts = { 0, 0 };

                if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0 && ts.tv_sec - st->x3d8.tv_sec > 15) {
                    st->xf8 = 6;
                    st->xf0 = 4;
                    st->x2c = 3;
                }
            }
            break;
        }
        if (sense.b[19] == 1) {
            st->xfc = 1;
            st->x100 = sense.b[18];
        } else if (sense.b[19] == 2) {
            st->x10c = 4;
            st->xfc = 4;
            st->x100 = sense.b[18];
        } else {
            st->xfc = 0;
            st->x100 = 0x80000000;
        }
        if (changed != NULL)
            *changed = d;
    }
}

int drive_shinwa_status(struct mldr_iface *ifc, struct mldr_event *ev)
{
    int ret = MLDR_EINVAL;
    unsigned err = 0;
    unsigned char prev;
    unsigned char present = 0;
    unsigned char open = 0;
    struct atapi_sense sense;
    unsigned char changed;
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
                if (ret != 0)
                    return ret;
                changed = 0;
                st->xf4 = open ? 1 : 2;
                drive_shinwa_sense(st, err, sense, &changed);
                if (present != prev) {
                    if (present != 0 && err == 0) {
                        unsigned cap = 0;

                        if (AtapiCtrlOpReadCapacity(dev, &dev->fd, &cap, &err) == 0) {
                            if (err != 0)
                                st->x2c = 3;
                            else
                                st->x2c = 2;
                        }
                    } else if (changed) {
                        st->x2c = 0;
                    }
                }
                if (ev->x2c != st->x2c && st->x2c != 0)
                    st->slot[0] = 1;
                ret = drive_generic_genevent(ifc, ev, (struct mldr_status *)st);
            }
        }
    }
    return ret;
}
