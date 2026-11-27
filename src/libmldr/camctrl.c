#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <devctl.h>
#include "mldr.h"

int camctrl_init(void *arg, struct mldr_iface *ifc);
int camctrl_shutdown(struct mldr_iface *ifc);

int camctrl_driveinfo(struct mldr_iface *ifc, void *info)
{
    struct cam_device *dev;
    int ret = MLDR_EINVAL;

    if (ifc != NULL && info != NULL) {
        dev = ifc->dev;
        if (dev != NULL) {
            ret = MLDR_ENODEV;
            if (dev->valid) {
                memcpy(info, &dev->info, sizeof dev->info);
                ret = 0;
            }
        }
    }
    return ret;
}

int camctrl_eject(struct mldr_iface *ifc)
{
    struct cam_device *dev;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL)
            ret = devctl(dev->fd, 0xc01, NULL, 0, NULL);
    }
    return ret;
}

int camctrl_retract(struct mldr_iface *ifc)
{
    struct cam_device *dev;
    int ret = MLDR_EINVAL;

    if (ifc != NULL) {
        dev = ifc->dev;
        if (dev != NULL)
            ret = devctl(dev->fd, 0xc02, NULL, 0, NULL);
    }
    return ret;
}

static int camctrl_deviceopen(struct cam_device *dev, int *fd)
{
    int ret = 0;
    int n;

    if (dev != NULL && fd != NULL) {
        n = snprintf(dev->path, sizeof dev->path, "/dev/cam0/00%d", dev->unit);
        if (n < 0)
            ret = n;
        if (ret == 0) {
            *fd = open(dev->path, O_RDONLY);
            if (*fd < 0) {
                perror("camctrl_deviceopen");
                ret = *fd;
                *fd = 0;
            }
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int camctrl_init(void *arg, struct mldr_iface *ifc)
{
    struct cam_device *dev;
    int ret = 0;

    if (ifc != NULL) {
        memset(ifc, 0, sizeof *ifc);
        ifc->arg = arg;
        ifc->state = 0;
        ifc->name = "cam_interface";
        ifc->type = 1;
        dev = calloc(1, sizeof *dev);
        ifc->dev = dev;
        if (dev == NULL) {
            perror("camctrl_init");
            ret = ENOMEM;
        } else {
            memset(dev, 0, sizeof *dev);
            ifc->ops.init = camctrl_init;
            ifc->ops.shutdown = camctrl_shutdown;
            ifc->ops.driveinfo = camctrl_driveinfo;
            ifc->ops.eject = camctrl_eject;
            ifc->ops.retract = camctrl_retract;
            dev->unit = ifc->unit;
            ret = camctrl_deviceopen(dev, &dev->fd);
            if (ret == 0)
                ret = camctrl_deviceopen(dev, &dev->fd2);
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

static int camctrl_deviceclose(struct cam_device *dev, int *fd)
{
    int ret = 0;

    if (dev != NULL && fd != NULL) {
        if (*fd > 0) {
            ret = close(*fd);
            *fd = 0;
        }
    } else {
        ret = MLDR_EINVAL;
    }
    return ret;
}

int camctrl_shutdown(struct mldr_iface *ifc)
{
    struct cam_device *dev;
    int ret;

    if (ifc == NULL)
        return MLDR_EINVAL;
    dev = ifc->dev;
    ret = camctrl_deviceclose(dev, &dev->fd);
    if (ret == 0)
        ret = camctrl_deviceclose(dev, &dev->fd2);
    return ret;
}
