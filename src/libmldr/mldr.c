#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/neutrino.h>
#include "mldr.h"

static const char name_eject[11];
static const char name_retract[13];
static const char name_load[10];
static const char name_close_door[16];
static const char name_select_slot[17];
static const char name_eject_slot[16];
static const char name_driveaccess_set[21];
static const char name_driveaccess_get[21];
static const char name_poll_drive[16];
static const char name_init_mechanism[20];
static const char name_shutdown[14];
static const char name_cb_notify[15];
static const char name_drivespeed_set[20];
static const char name_drivespeed_get[20];

int rawatapictrl_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg);
int camctrl_init(void *arg, struct mldr_iface *ifc);

struct mldr_interface interfaces[3] = {
    { 0, rawatapictrl_init },
    { 1, camctrl_init },
    { 2, NULL },
};

static void *mldr_thread(void *arg);

int mldr_config(struct mldr_handle *h, int op, struct mldr_config *cfg)
{
    int ret = 0;
    unsigned mask;

    if (h != NULL && cfg != NULL) {
        if (op == 0 || op == 2) {
            mask = cfg->mask;
            h->mode = cfg->mode;
            if (mask & 1)
                h->xc = cfg->x8;
            if (mask & 2)
                h->idx = cfg->idx;
            if (mask & 0x20)
                h->x18 = cfg->x14;
            if (mask & 0x10)
                h->thread = cfg->thread;
            if (mask & 0x40) {
                h->flags = cfg->flags;
                h->debug = cfg->flags & 0xf0000000;
            }
        }
        if (op == 1 || op == 2) {
            cfg->mode = h->mode;
            cfg->x8 = h->xc;
            cfg->idx = h->idx;
            cfg->x14 = h->x18;
            cfg->thread = h->thread;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int mldr_init(struct mldr_handle **out, struct mldr_config *cfg, struct mldr_callbacks *cb)
{
    int ret = ENOMEM;
    struct mldr_handle *h;
    int i;
    int err = 0;
    int n = 3;
    pthread_attr_t attr;

    h = calloc(1, sizeof *h);
    if (h != NULL) {
        memset(h, 0, sizeof *h);
        h->ver.x0 = 1;
        h->ver.x2 = 64;
        snprintf(h->ver.date, sizeof h->ver.date, "%s", "Jun  5 2013");
        ret = snprintf(h->ver.time, sizeof h->ver.time, "%s", "16:16:34");
        h->ev.xf8 = -1;
        h->ev.xf4 = -1;
        h->ev.xf0 = -1;
        h->ev.x10c = -1;
        h->ev.xfc = -1;
        h->ev.x2c = -1;
        h->mode = 0;
        h->idx = 0;
        h->xc = 1;
        h->thread = 1;
        h->x18 = 500;
        if (cfg != NULL)
            ret = mldr_config(h, 0, cfg);
        if (cb != NULL)
            memmove(&h->cb, cb, sizeof h->cb);
        for (i = 0; i < n; i++) {
            if (interfaces[i].init != NULL) {
                ret = interfaces[i].init(h, &h->iface[i], cfg);
                if (ret != 0 && ret != -1105)
                    break;
            }
        }
        if (ret == 0) {
            if (h->thread) {
                pthread_attr_init(&attr);
                pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
                err = pthread_create(&h->tid, &attr, mldr_thread, h);
                if (err != 0) {
                    if (h->debug)
                        slogf(MLDR_SLOGC, 6, "libmldr:%s:: error creating thread (%d)", __FUNCTION__, errno);
                    ret = err;
                }
            }
            if (ret == 0) {
                if (out != NULL)
                    *out = h;
            }
        }
    }
    return ret;
}

int mldr_get_drive_info(struct mldr_handle *h, struct mldr_driveinfo *info)
{
    int ret = MLDR_EINVAL;

    if (h != NULL && info != NULL)
        ret = h->iface[h->idx].ops.driveinfo(&h->iface[h->idx], info);
    return ret;
}

int mldr_get_version_info(struct mldr_handle *h, struct mldr_version *ver)
{
    int ret = 0;

    if (h != NULL && ver != NULL)
        memmove(ver, &h->ver, sizeof *ver);
    else
        ret = MLDR_EINVAL;
    return ret;
}

static void *mldr_thread(void *arg)
{
    struct mldr_handle *h = arg;
    struct sigevent ev;
    struct _pulse msg[8];
    int err = 0;

    if (h != NULL) {
        h->chid = ChannelCreate(0);
        ev.sigev_notify = SIGEV_PULSE;
        ev.sigev_coid = ConnectAttach(0, 0, h->chid, _NTO_SIDE_CHANNEL, 0);
        ev.sigev_priority = getprio(0);
        ev.sigev_code = 1;
        if ((err = timer_create(CLOCK_MONOTONIC, &ev, &h->timer)) == 0) {
            h->its.it_value.tv_sec = 0;
            h->its.it_value.tv_nsec = 500000000;
            h->its.it_interval.tv_nsec = 500000000;
            h->its.it_interval.tv_sec = 0;
            if ((err = timer_settime(h->timer, 0, &h->its, NULL)) == 0) {
                for (;;) {
                    if (MsgReceive(h->chid, msg, sizeof msg, NULL) == 0 && msg[0].code == 1
                        && h->iface[h->idx].ops.poll_drive != NULL)
                        h->iface[h->idx].ops.poll_drive(&h->iface[h->idx], &h->ev);
                }
            }
        }
    }
    return NULL;
}

int mldr_eject(struct mldr_handle *h)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_eject);
        if (h->iface[idx].ops.eject != NULL) {
            ret = h->iface[idx].ops.eject(&h->iface[idx]);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_eject);
        }
    }
    return ret;
}

int mldr_retract(struct mldr_handle *h)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_retract);
        if (h->iface[idx].ops.retract != NULL) {
            ret = h->iface[idx].ops.retract(&h->iface[idx]);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_retract);
        }
    }
    return ret;
}

int mldr_load(struct mldr_handle *h)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_load);
        if (h->iface[idx].ops.load != NULL) {
            ret = h->iface[idx].ops.load(&h->iface[idx]);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_load);
        }
    }
    return ret;
}

int mldr_close_door(struct mldr_handle *h)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_close_door);
        if (h->iface[idx].ops.close_door != NULL) {
            ret = h->iface[idx].ops.close_door(&h->iface[idx]);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_close_door);
        }
    }
    return ret;
}

int mldr_select_slot(struct mldr_handle *h, signed char slot)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_select_slot);
        if (h->iface[idx].ops.select_slot != NULL) {
            ret = h->iface[idx].ops.select_slot(&h->iface[idx], slot);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_select_slot);
        }
    }
    return ret;
}

int mldr_eject_slot(struct mldr_handle *h, signed char slot)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_eject_slot);
        if (h->iface[idx].ops.eject_slot != NULL) {
            ret = h->iface[idx].ops.eject_slot(&h->iface[idx], slot);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_eject_slot);
        }
    }
    return ret;
}

int mldr_driveaccess_set(struct mldr_handle *h, int access)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_driveaccess_set);
        if (h->iface[idx].ops.driveaccess_set != NULL) {
            ret = h->iface[idx].ops.driveaccess_set(&h->iface[idx], access);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_driveaccess_set);
        }
    }
    return ret;
}

int mldr_driveaccess_get(struct mldr_handle *h, int *access)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_driveaccess_get);
        if (h->iface[idx].ops.driveaccess_get != NULL) {
            ret = h->iface[idx].ops.driveaccess_get(&h->iface[idx], access);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_driveaccess_get);
        }
    }
    return ret;
}

int mldr_poll_drive(struct mldr_handle *h)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_poll_drive);
        if (h->iface[idx].ops.poll_drive != NULL) {
            ret = h->iface[idx].ops.poll_drive(&h->iface[idx], &h->ev);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_poll_drive);
        }
    }
    return ret;
}

int mldr_init_mechanism(struct mldr_handle *h)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_init_mechanism);
        if (h->iface[idx].ops.init_mechanism != NULL) {
            ret = h->iface[idx].ops.init_mechanism(&h->iface[idx]);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_init_mechanism);
        }
    }
    return ret;
}

int mldr_shutdown(struct mldr_handle *h)
{
    int ret = 0;
    int i;
    int rc;

    if (h != NULL) {
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_shutdown);
        for (i = 0; i <= 2; i++) {
            if (h->iface[i].ops.shutdown != NULL) {
                rc = h->iface[i].ops.shutdown(&h->iface[i]);
                if (rc != 0) {
                    ret = rc;
                    if (h->debug)
                        slogf(MLDR_SLOGC, 6, "libmldr:%s:: failure of interface shutdown, opmode(%d)...",
                              name_shutdown, i);
                }
            }
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int mldr_cb_notify(struct mldr_iface *ifc, int event, void *data)
{
    int ret = 0;
    struct mldr_handle *h;

    if (ifc != NULL) {
        h = ifc->arg;
        if (h != NULL) {
            switch (event) {
            case 1:
                if (h->cb.mech != NULL) {
                    h->ev.xf8 = (int)data;
                    ret = h->cb.mech(h, data);
                    if ((unsigned char)ifc->debug > 2)
                        slogf(MLDR_SLOGC, 6,
                              "libmldr:%s:: callback 'MLDR_CB_STATUS_MECHANICAL' received:mech_stat:%d",
                              name_cb_notify, data);
                }
                break;
            case 2:
                if (h->cb.door != NULL) {
                    h->ev.xf4 = (int)data;
                    ret = h->cb.door(h, data);
                    if ((unsigned char)ifc->debug > 2)
                        slogf(MLDR_SLOGC, 6, "libmldr:%s:: callback 'MLDR_CB_STATUS_DOOR' received:door:%d",
                              name_cb_notify, data);
                }
                break;
            case 3:
                if (h->cb.disc_status != NULL) {
                    h->ev.xf0 = (int)data;
                    ret = h->cb.disc_status(h, data);
                    if ((unsigned char)ifc->debug > 2)
                        slogf(MLDR_SLOGC, 6,
                              "libmldr:%s:: callback 'MLDR_CB_STATUS_DISC' received:disc_status:%d",
                              name_cb_notify, data);
                }
                break;
            case 4:
                if (h->cb.slot != NULL && data != NULL) {
                    memmove(h->ev.slots, data, sizeof h->ev.slots);
                    ret = h->cb.slot(h, h->ev.slots);
                    if ((unsigned char)ifc->debug > 2)
                        slogf(MLDR_SLOGC, 6, "libmldr:%s:: callback 'MLDR_CB_INFO_SLOT' received:curr_slot:%d",
                              name_cb_notify, ((unsigned char *)data)[1]);
                }
                break;
            case 5:
                if (h->cb.disc != NULL && data != NULL) {
                    memmove(&h->ev.x2c, data, 196);
                    ret = h->cb.disc(h, &h->ev.x2c);
                    if ((unsigned char)ifc->debug > 2)
                        slogf(MLDR_SLOGC, 6, "libmldr:%s:: callback 'MLDR_CB_INFO_DISC' received:disc_type:%d",
                              name_cb_notify, *(int *)data);
                }
                break;
            case 6:
                if (h->cb.drive != NULL && data != NULL) {
                    memmove(h->ev.drive, data, sizeof h->ev.drive);
                    ret = h->cb.drive(h, h->ev.drive);
                    if ((unsigned char)ifc->debug > 2)
                        slogf(MLDR_SLOGC, 6,
                              "libmldr:%s:: callback 'MLDR_CB_INFO_DRIVE' received:drive_type:%d",
                              name_cb_notify, ((int *)data)[1]);
                }
                break;
            case 7:
                if (h->cb.temp != NULL && data != NULL) {
                    memmove(&h->ev.xfc, data, 16);
                    ret = h->cb.temp(h, &h->ev.xfc);
                    if ((unsigned char)ifc->debug > 2)
                        slogf(MLDR_SLOGC, 6,
                              "libmldr:%s:: callback 'MLDR_CB_INFO_TEMPERATURE' received:temp_state:%d",
                              name_cb_notify, *(int *)data);
                }
                break;
            case 8:
                if (h->cb.error != NULL) {
                    h->ev.x10c = (int)data;
                    ret = h->cb.error(h, data);
                    if ((unsigned char)ifc->debug > 2)
                        slogf(MLDR_SLOGC, 6,
                              "libmldr:%s:: callback 'MLDR_CB_ERROR_CODE' received:error_code:%d",
                              name_cb_notify, data);
                }
                break;
            }
            if ((unsigned char)ifc->debug > 2)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: callback for event (%d) received", name_cb_notify, event);
        } else {
            ret = MLDR_EINVAL;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int mldr_drivespeed_set(struct mldr_handle *h, int slot, int *speed)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_drivespeed_set);
        if (h->iface[idx].ops.drivespeed_set != NULL) {
            ret = h->iface[idx].ops.drivespeed_set(&h->iface[idx], slot, speed);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_drivespeed_set);
        }
    }
    return ret;
}

int mldr_drivespeed_get(struct mldr_handle *h, int slot, int *speed)
{
    int ret = MLDR_EINVAL;
    int idx;

    if (h != NULL) {
        idx = h->idx;
        if (h->debug)
            slogf(MLDR_SLOGC, 6, "libmldr:%s:: call", name_drivespeed_get);
        if (h->iface[idx].ops.drivespeed_get != NULL) {
            ret = h->iface[idx].ops.drivespeed_get(&h->iface[idx], slot, speed);
        } else {
            ret = -1001;
            if (h->debug)
                slogf(MLDR_SLOGC, 6, "libmldr:%s:: function is not supported...", name_drivespeed_get);
        }
    }
    return ret;
}

static const char name_eject[11] = "mldr_eject";
static const char name_retract[13] = "mldr_retract";
static const char name_load[10] = "mldr_load";
static const char name_close_door[16] = "mldr_close_door";
static const char name_select_slot[17] = "mldr_select_slot";
static const char name_eject_slot[16] = "mldr_eject_slot";
static const char name_driveaccess_set[21] = "mldr_driveaccess_set";
static const char name_driveaccess_get[21] = "mldr_driveaccess_get";
static const char name_poll_drive[16] = "mldr_poll_drive";
static const char name_init_mechanism[20] = "mldr_init_mechanism";
static const char name_shutdown[14] = "mldr_shutdown";
static const char name_cb_notify[15] = "mldr_cb_notify";
static const char name_drivespeed_set[20] = "mldr_drivespeed_set";
static const char name_drivespeed_get[20] = "mldr_drivespeed_get";
