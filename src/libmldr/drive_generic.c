#include <errno.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mldr.h"

static const char name_driveinfo[24];
static const char name_checksensecode[29];

int drive_generic_shutdown(struct mldr_iface *ifc);
int drive_generic_eject(struct mldr_iface *ifc);
int drive_generic_retract(struct mldr_iface *ifc);
int drive_generic_driveinfo(struct mldr_iface *ifc, struct mldr_driveinfo *info);
int drive_generic_driveaccess_set(struct mldr_iface *ifc, int access);
int drive_generic_driveaccess_get(struct mldr_iface *ifc, int *access);

int drive_generic_initfn(struct drive_generic *gen)
{
    int ret = 0;

    if (gen != NULL) {
        gen->ops.shutdown = drive_generic_shutdown;
        gen->ops.eject = drive_generic_eject;
        gen->ops.retract = drive_generic_retract;
        gen->ops.driveinfo = drive_generic_driveinfo;
        gen->ops.driveaccess_set = drive_generic_driveaccess_set;
        gen->ops.driveaccess_get = drive_generic_driveaccess_get;
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int drive_generic_init(struct drive_generic *gen)
{
    int ret = 0;

    if (gen != NULL) {
        memset(gen, 0, sizeof *gen);
        gen->status = 0;
        gen->name = "Generic";
        gen->model = "any";
        gen->type = 1;
        ret = drive_generic_initfn(gen);
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int drive_generic_initdata(struct drive_generic *gen, struct mldr_status *st)
{
    int ret = 0;
    char i;

    if (gen != NULL && st != NULL) {
        st->x2c = 0;
        st->xf4 = 0;
        st->xf0 = 0;
        st->xf8 = 0;
        st->xfc = 0;
        st->x100 = 0x80000000;
        st->nslots = gen->type;
        for (i = 0; i < 10; i++) {
            if (i < st->nslots)
                st->slot[i] = 0;
            else
                st->slot[i] = 3;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int drive_generic_eject(struct mldr_iface *ifc)
{
    struct atapi_device *dev;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL)
            ret = AtapiCtrlOpEject(dev, &dev->fd);
    }
    return ret;
}

int drive_generic_retract(struct mldr_iface *ifc)
{
    struct atapi_device *dev;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL)
            ret = AtapiCtrlOpRetract(dev, &dev->fd);
    }
    return ret;
}

int drive_generic_driveinfo(struct mldr_iface *ifc, struct mldr_driveinfo *info)
{
    struct atapi_device *dev;
    char blank[10];
    unsigned err;
    int ret = 0;

    if (ifc != NULL && info != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            err = 0;
            memset(blank, ' ', sizeof blank);
            ret = AtapiCtrlOpInquiry(dev, &dev->fd, info, &err);
            if (ret == 0 && err != 0) {
                ret = AtapiCtrlOpInquiry(dev, &dev->fd, info, &err);
                if (ret == 0 && err != 0)
                    ret = -1200;
            } else if (ret == 260) {
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: TIMEOUT::RETRY", name_driveinfo);
                sleep(5);
                ret = AtapiCtrlOpInquiry(dev, &dev->fd, info, &err);
                if (ret == 0 && err != 0)
                    ret = -1200;
            } else if (memcmp(info->vendor, blank, 5) == 0 || memcmp(info->product, blank, 8) == 0) {
                slogf(MLDR_SLOGC, 6, "libmldr:%s::unable to recover correct drive info, retry", name_driveinfo);
                sleep(1);
                ret = AtapiCtrlOpInquiry(dev, &dev->fd, info, &err);
                if (ret == 0 && err != 0)
                    ret = -1200;
            }
        } else {
            ret = MLDR_EINVAL;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int drive_generic_checksensecode(struct mldr_status *st, unsigned code, unsigned char *changed)
{
    int flag = 0;

    if (st == NULL)
        return 0;
    if (st->x10c)
        st->x10c = 0;
    switch (code) {
    case 0:
        flag = 1;
        st->xfc = 1;
        st->xf8 = 6;
        st->xf0 = 4;
        break;
    case 0x20400:
    case 0x65380:
        st->xf8 = 6;
        flag = 1;
        st->xf0 = 5;
        break;
    case 0x20401:
        flag = 1;
        st->xf8 = 2;
        st->xf0 = 0;
        break;
    case 0x20402:
        st->xf8 = 3;
        flag = 1;
        st->xf0 = 0;
        break;
    case 0x23000:
    case 0x23001:
    case 0x23002:
    case 0x25700:
        flag = 0;
        st->xf8 = 6;
        st->xf0 = 4;
        st->x2c = 3;
        break;
    case 0x23e00:
        st->xfc = 1;
        break;
    case 0x23a00:
        flag = 1;
        break;
    case 0x43e01:
        st->xfc = 4;
        st->x10c = 4;
        break;
    case 0x23a01:
    case 0x23a02:
    case 0x62800:
        flag = 1;
        break;
    case 0x45300:
        st->xf0 = 6;
        flag = 1;
        st->x10c = 1;
        break;
    case 0x62900:
    case 0x62901:
    case 0x62902:
    case 0x62903:
    case 0x62904:
        st->xf8 = 1;
        st->xf0 = 0;
        st->x10c = 3;
        break;
    }
    if (code != st->last_sense) {
        st->last_sense = code;
        if (st->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: sense code(0x%08X)", name_checksensecode, code);
    }
    if (changed != NULL)
        *changed = flag;
    return 0;
}

int drive_generic_genevent(struct mldr_iface *ifc, struct mldr_event *ev, struct mldr_status *st)
{
    int ret = 0;

    if (ifc != NULL && ev != NULL && st != NULL) {
        if (ev->xf8 != st->xf8)
            ret = mldr_cb_notify(ifc, 1, (void *)st->xf8);
        if (ev->xf0 != st->xf0)
            ret = mldr_cb_notify(ifc, 3, (void *)st->xf0);
        if (memcmp(ev->slots, st, sizeof ev->slots) != 0)
            ret = mldr_cb_notify(ifc, 4, st);
        if (ev->xf4 != st->xf4)
            ret = mldr_cb_notify(ifc, 2, (void *)st->xf4);
        if (ev->x2c != st->x2c)
            ret = mldr_cb_notify(ifc, 5, &st->x2c);
        if (ev->xfc != st->xfc || ev->x100 != st->x100)
            ret = mldr_cb_notify(ifc, 7, &st->xfc);
        if (ev->x10c != st->x10c || st->x10c == 3)
            ret = mldr_cb_notify(ifc, 8, (void *)st->x10c);
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int drive_generic_emitevent(struct mldr_iface *ifc, struct mldr_event *ev, struct mldr_status *st, int event)
{
    int ret = 0;

    if (ifc != NULL && ev != NULL && st != NULL) {
        switch (event) {
        case 1:
            if (ev->xf8 != st->xf8)
                ret = mldr_cb_notify(ifc, 1, (void *)st->xf8);
            break;
        case 3:
            if (ev->xf0 != st->xf0)
                ret = mldr_cb_notify(ifc, 3, (void *)st->xf0);
            break;
        case 4:
            if (memcmp(ev->slots, st, sizeof ev->slots) != 0)
                ret = mldr_cb_notify(ifc, 4, st);
            break;
        case 2:
            if (ev->xf4 != st->xf4)
                ret = mldr_cb_notify(ifc, 2, (void *)st->xf4);
            break;
        case 5:
            if (ev->x2c != st->x2c)
                ret = mldr_cb_notify(ifc, 5, &st->x2c);
            break;
        case 6:
            break;
        case 7:
            if (ev->xfc != st->xfc || ev->x100 != st->x100)
                ret = mldr_cb_notify(ifc, 7, &st->xfc);
            break;
        case 8:
            if (ev->x10c != st->x10c || st->x10c == 3)
                ret = mldr_cb_notify(ifc, 8, (void *)st->x10c);
            break;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int drive_generic_detectmediatype(struct mldr_iface *ifc, struct mldr_status *st)
{
    struct atapi_device *dev;
    struct dvd_physinfo phys;
    unsigned char bca[188];
    unsigned err;
    int ret = 0;

    if (ifc != NULL && st != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            err = 0;
            memset(&phys, 0, sizeof phys);
            memset(bca, 0, sizeof bca);
            ret = AtapiCtrlOpReadDvdStructPhysicalInfo(dev, &dev->fd, 0, &phys, &err);
            if (ret == 0) {
                if (err - 0x23000 <= 2)
                    st->x2c = 3;
                else if (err != 0)
                    st->x2c = 2;
                else
                    st->x2c = 1;
            }
            if (ret == 0 && st->x2c == 1) {
                ret = AtapiCtrlOpReadDvdStructBCA(dev, &dev->fd, 0, bca, &err);
                if (ret == 0)
                    memcpy(st->bca, bca, sizeof st->bca);
                else
                    ret = 0;
            } else {
                memset(st->bca, 0, sizeof st->bca);
            }
        } else {
            ret = MLDR_EINVAL;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int drive_generic_shutdown(struct mldr_iface *ifc)
{
    struct atapi_device *dev;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL && dev->gen.priv != NULL) {
            free(dev->gen.priv);
            dev->gen.priv = NULL;
            ret = 0;
        }
    }
    return ret;
}

int drive_generic_driveaccess_set(struct mldr_iface *ifc, int access)
{
    struct atapi_device *dev;
    struct {
        int op;
        unsigned mode;
    } arg;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            memset(&arg, 0, sizeof arg);
            arg.op = 2;
            if (access == 1)
                arg.mode = 1;
            else
                arg.mode = 0x80;
            ret = AtapiCtrlDevctl(dev, &dev->fd, 0xc00813d1, &arg, sizeof arg);
            if (ret == 0)
                ifc->access = access;
        }
    }
    return ret;
}

int drive_generic_driveaccess_get(struct mldr_iface *ifc, int *access)
{
    struct atapi_device *dev;
    struct {
        int op;
        unsigned mode;
    } arg;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            memset(&arg, 0, sizeof arg);
            arg.op = 1;
            ret = AtapiCtrlDevctl(dev, &dev->fd, 0xc00813d1, &arg, sizeof arg);
            if (ret == 0) {
                switch (arg.mode) {
                case 0:
                case 1:
                case 0x80:
                    ifc->access = 0;
                    break;
                default:
                    ifc->access = 1;
                    break;
                }
                if (access != NULL)
                    *access = ifc->access;
            }
        }
    }
    return ret;
}

int drive_generic_drivespeed_get(struct mldr_status *h, int slot, int *speed)
{
    int ret = 0;

    if (h != NULL && speed != NULL) {
        if (h->spd[slot].valid)
            *speed = h->spd[slot].speed;
        else
            ret = -1102;
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

static const char name_driveinfo[24] = "drive_generic_driveinfo";
static const char name_checksensecode[29] = "drive_generic_checksensecode";
