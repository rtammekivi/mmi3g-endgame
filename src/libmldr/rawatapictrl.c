#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mldr.h"

int drive_fujitsu_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg);
int drive_matsushita_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg);
int drive_shinwa_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg);
int drive_philips_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg);
int drive_philips_dvdm5_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg);

static struct drive_entry {
    const char *vendor;
    const char *product;
    int (*init)(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg);
} drives[] = {
    { "FJ-TEN  ", NULL, drive_fujitsu_init },
    { "MATSHITA", NULL, drive_matsushita_init },
    { "Shinwa", NULL, drive_shinwa_init },
    { " PHILIPS", "CDM-M8", drive_philips_init },
    { "Philips", "CDM-M8", drive_philips_init },
    { "PLDS AUT", "DVD-M5", drive_philips_dvdm5_init },
};

int rawatapictrl_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg);
int rawatapictrl_shutdown(struct mldr_iface *ifc);
int rawatapictrl_driveinfo(struct mldr_iface *ifc, void *info);
int rawatapictrl_config(struct mldr_iface *ifc, struct mldr_config *cfg);
static const char init_name[18];

int rawatapictrl_init(void *arg, struct mldr_iface *ifc, struct mldr_config *cfg)
{
    struct atapi_device *dev;
    char tmp[0x120];
    int ret = 0;

    if (ifc != NULL) {
        memset(ifc, 0, sizeof *ifc);
        memset(tmp, 0, sizeof tmp);
        ifc->state = 0;
        ifc->name = "rawatapi_interface";
        ifc->type = 1;
        ifc->arg = arg;
        if (cfg != NULL)
            ifc->debug = (cfg->flags >> 25) & 1 ? cfg->flags : 0;
        dev = calloc(1, sizeof *dev);
        ifc->dev = dev;
        if (dev == NULL) {
            perror("InterfaceRawAtapi_Info");
            ret = ENOMEM;
        } else {
            ifc->ops.init = rawatapictrl_init;
            ifc->ops.shutdown = rawatapictrl_shutdown;
            ifc->ops.driveinfo = rawatapictrl_driveinfo;
            ifc->ops.config = rawatapictrl_config;
            memset(dev, 0, sizeof *dev);
            dev->unit = ifc->unit;
            ret = drive_generic_init(&dev->gen);
            if (ret == 0) {
                ifc->ops.eject = dev->gen.ops.eject;
                ifc->ops.retract = dev->gen.ops.retract;
                ret = AtapiCtrlDeviceOpen(dev, &dev->fd);
                if (ret == 0)
                    ret = AtapiCtrlDeviceOpen(dev, &dev->fd2);
                if (ret == 0 && dev->gen.ops.driveinfo != NULL)
                    ret = dev->gen.ops.driveinfo(ifc, &dev->info);
                if (ret == 0) {
                    dev->valid = 1;
                    if (ifc->debug)
                        slogf(MLDR_SLOGC, 6, "libmldr:%s:: found device (%s)", init_name,
                              dev->info.vendor);
                    int i;
                    int n = 6;

                    for (i = 0; i < n; i++) {
                        struct drive_entry *e = &drives[i];

                        if (e->vendor != NULL && strcmp(e->vendor, dev->info.vendor) == 0
                            && (e->product == NULL || strstr(dev->info.product, e->product) != NULL)) {
                            slogf(MLDR_SLOGC, 6,
                                  "libmldr:%s::corresponding device support:vendor(%-9s),product_id(%-17s)",
                                  init_name, dev->info.vendor, dev->info.product);
                            ret = e->init(arg, ifc, cfg);
                            if (ret == 0) {
                                ifc->ops.driveaccess_set = dev->gen.ops.driveaccess_set;
                                ifc->ops.driveaccess_get = dev->gen.ops.driveaccess_get;
                                ifc->ops.drivespeed_set = dev->gen.ops.drivespeed_set;
                                ifc->ops.drivespeed_get = dev->gen.ops.drivespeed_get;
                                ifc->ops.retract = dev->gen.ops.retract;
                                ifc->ops.eject = dev->gen.ops.eject;
                                ifc->ops.retract = dev->gen.ops.retract;
                                ifc->ops.load = dev->gen.ops.load;
                                ifc->ops.select_slot = dev->gen.ops.select_slot;
                                ifc->ops.eject_slot = dev->gen.ops.eject_slot;
                                ifc->ops.init_mechanism = dev->gen.ops.init_mechanism;
                                ifc->ops.poll_drive = dev->gen.ops.poll_drive;
                                ifc->ops.close_door = dev->gen.ops.close_door;
                                dev->info.type = dev->gen.type;
                                dev->info.status = dev->gen.status;
                                ret = mldr_cb_notify(ifc, 6, &dev->info);
                            }
                            break;
                        }
                    }
                }
            }
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

static const char init_name[18] = "rawatapictrl_init";

int rawatapictrl_shutdown(struct mldr_iface *ifc)
{
    struct atapi_device *dev;
    int ret = MLDR_EINVAL;
    int r;

    if (ifc != NULL) {
        dev = ifc->dev;
        ret = AtapiCtrlDeviceClose(dev, &dev->fd);
        if (ret == 0)
            ret = AtapiCtrlDeviceClose(dev, &dev->fd2);
        if (dev->gen.ops.shutdown != NULL) {
            r = dev->gen.ops.shutdown(ifc);
            if (ret == 0)
                ret = r;
        }
        free(ifc->dev);
        ifc->dev = NULL;
    }
    return ret;
}

int rawatapictrl_driveinfo(struct mldr_iface *ifc, void *info)
{
    struct atapi_device *dev;
    int ret = MLDR_EINVAL;

    if (ifc != NULL && info != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            if (dev->valid) {
                memcpy(info, &dev->info, sizeof dev->info);
                ret = 0;
            } else {
                ret = MLDR_ENODEV;
            }
        }
    }
    return ret;
}

int rawatapictrl_config(struct mldr_iface *ifc, struct mldr_config *cfg)
{
    struct atapi_device *dev;
    int ret = 0;

    if (ifc != NULL && cfg != NULL) {
        dev = ifc->dev;
        if ((cfg->flags >> 25) & 1) {
            ifc->debug = cfg->flags & 0xff0000;
            if (dev->gen.ops.config != NULL)
                ret = dev->gen.ops.config(ifc, cfg);
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}
