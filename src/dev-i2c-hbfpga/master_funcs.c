#include <errno.h>
#include <stdio.h>
#include "resmgr.h"

static void *default_init(int argc, char *argv[])
{
    return NULL;
}

static void default_fini(void *hdl)
{
}

static i2c_status_t default_transfer(void *hdl, void *buf, unsigned int len, unsigned int stop)
{
    return I2C_STATUS_DONE | I2C_STATUS_ERROR;
}

static int default_driver_info(void *hdl, i2c_driver_info_t *info)
{
    errno = ENOSYS;
    return -1;
}

static int default_version_info(i2c_libversion_t *version)
{
    errno = ENOSYS;
    return -1;
}

static int default_abort(void *hdl, int rcvid)
{
    errno = ENOSYS;
    return -1;
}

static int default_ctl(void *hdl, int cmd, void *msg, int msglen, int *nbytes, int *info)
{
    return ENOSYS;
}

static int default_set_bus_speed(void *hdl, unsigned int speed, unsigned int *ospeed)
{
    errno = ENOSYS;
    return -1;
}

static int default_set_slave_addr(void *hdl, unsigned int addr, unsigned int fmt)
{
    errno = ENOSYS;
    return -1;
}

static void default_getfuncs(i2c_master_funcs_t *funcs)
{
    if (funcs != NULL) {
        funcs->size = sizeof(*funcs);
        funcs->version_info = default_version_info;
        funcs->driver_info = default_driver_info;
        funcs->init = default_init;
        funcs->fini = default_fini;
        funcs->recv = default_transfer;
        funcs->send = default_transfer;
        funcs->abort = default_abort;
        funcs->ctl = default_ctl;
        funcs->set_bus_speed = default_set_bus_speed;
        funcs->set_slave_addr = default_set_slave_addr;
    }
}

int i2c_getfuncs(i2c_dev_t *dev)
{
    i2c_libversion_t version;

    if (dev == NULL)
        return -1;
    default_getfuncs(&dev->mfuncs);
    if (i2c_master_getfuncs(&dev->mfuncs, sizeof(dev->mfuncs)) == -1)
        return -1;
    if (dev->mfuncs.version_info(&version) == -1)
        fprintf(stderr, "Warning: No version info\n");
    if (version.major != I2CLIB_VERSION_MAJOR || version.minor > I2CLIB_VERSION_MINOR) {
        fprintf(stderr, "Version mismatch: Library = v%d.%d, Driver = v%d.%d\n", I2CLIB_VERSION_MAJOR,
                I2CLIB_VERSION_MINOR, version.major, version.minor);
        return -1;
    }
    return 0;
}
