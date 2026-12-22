#include <errno.h>
#include <stdio.h>
#include <string.h>
#include "resmgr.h"

int main(int argc, char *argv[])
{
    i2c_dev_t dev;
    resmgr_opts_t opts;
    int n;
    int ret;

    memset(&dev, 0, sizeof(dev));
    memset(&opts, 0, sizeof(opts));
    n = i2c_parse_options(&opts, argc, argv);
    if (n == -1)
        return -1;
    argv[n] = NULL;
    if (i2c_getfuncs(&dev) == -1)
        return -1;
    dev.hdl = dev.mfuncs.init(n, argv);
    if (dev.hdl == NULL)
        return -1;
    if (dev.mfuncs.set_bus_speed(dev.hdl, opts.bus_speed, NULL) == -1) {
        fprintf(stderr, "Bad bus speed: %d: %s\n", opts.bus_speed, strerror(errno));
        dev.mfuncs.fini(dev.hdl);
        return -1;
    }
    dev.bus_speed = opts.bus_speed;
    ret = i2c_attach(&dev, &opts);
    dev.mfuncs.fini(dev.hdl);
    return ret;
}
