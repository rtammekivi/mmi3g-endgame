#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include "hb_i2c.h"
#include "hblog.h"

hb_i2c_t *init_dev_table(hb_i2c_t *dev)
{
    dev = malloc(sizeof(*dev));
    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        dev->bus_speed = 1;
        dev->tx_fifo_size = 0;
        dev->rx_fifo_size = 0;
        dev->len = 0;
        dev->ven_id = DEFAULT_VEN_ID;
        dev->dev_id = DEFAULT_DEV_ID;
        dev->offset = DEFAULT_OFFSET;
        dev->bar = DEFAULT_BAR;
        dev->intr = DEFAULT_INTR;
        dev->verbose = DEFAULT_VERBOSE;
        dev->intr_prio = DEFAULT_INTR_PRIO;
        dev->second_start = 0;
        dev->stop = 1;
        dev->mux = 1;
        dev->nack = 0;
        dev->mode = 0;
    }
    return dev;
}

void *hb_i2c_init(int argc, char *argv[])
{
    hb_i2c_t *dev = NULL;
    const char *label;
    const char *qnx_label;
    const char *date;
    int err;

    hb_process_started();
    label = hb_get_info("PLABEL");
    qnx_label = hb_get_info("QNX_LABEL");
    date = hb_get_info("DATE");
    hb_info("Label: %s QNX: %s Built: %s", label, qnx_label, date);
    err = ThreadCtl(_NTO_TCTL_IO, 0);
    if (err == 0) {
        dev = init_dev_table(NULL);
        if (dev != NULL) {
            dev = parse_options(dev, argc, argv);
            if (dev != NULL) {
                err = check_options(dev);
                if (err == 0) {
                    hb_info("Settings: dev_id=0x%x ven_id=0x%x offset=0x%x bar=0x%x intr=%d intr_prio=%d optv=%d",
                            dev->dev_id, dev->ven_id, dev->offset, dev->bar, dev->intr, dev->intr_prio, dev->verbose);
                    err = hb_fpga_i2c_init(dev);
                    if (err != 0)
                        hb_error("hb_fpga_i2c_init failed");
                } else {
                    hb_error("invalid args");
                }
            }
        } else {
            hb_error("allocate device-table failed");
        }
    } else {
        hb_error("invalid permissions");
    }
    if (err != 0) {
        free(dev);
        return NULL;
    }
    return dev;
}

void hb_i2c_fini(void *hdl)
{
    hb_i2c_t *dev = hdl;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        if (ConnectDetach(dev->coid) == -1)
            hb_error("ConnectDetach() failed");
        else if (ChannelDestroy(dev->chid) != -1)
            InterruptDetach(dev->iid);
        free(dev);
    }
}

int i2c_master_getfuncs(i2c_master_funcs_t *funcs, int tabsize)
{
    if (funcs != NULL) {
        I2C_ADD_FUNC(i2c_master_funcs_t, funcs, init, hb_i2c_init, tabsize);
        I2C_ADD_FUNC(i2c_master_funcs_t, funcs, fini, hb_i2c_fini, tabsize);
        I2C_ADD_FUNC(i2c_master_funcs_t, funcs, send, hb_i2c_send, tabsize);
        I2C_ADD_FUNC(i2c_master_funcs_t, funcs, recv, hb_i2c_recv, tabsize);
        I2C_ADD_FUNC(i2c_master_funcs_t, funcs, set_slave_addr, hb_i2c_set_slave_addr, tabsize);
        I2C_ADD_FUNC(i2c_master_funcs_t, funcs, set_bus_speed, hb_i2c_set_bus_speed, tabsize);
        I2C_ADD_FUNC(i2c_master_funcs_t, funcs, version_info, hb_i2c_version_info, tabsize);
        I2C_ADD_FUNC(i2c_master_funcs_t, funcs, driver_info, hb_i2c_driver_info, tabsize);
        I2C_ADD_FUNC(i2c_master_funcs_t, funcs, ctl, hb_i2c_ctl, tabsize);
    }
    return 0;
}

hb_i2c_t *parse_options(hb_i2c_t *dev, int argc, char *argv[])
{
    int c = 0;
    int speed = 0;
    int verbose = 0;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        while ((c = getopt(argc, argv, "vV:D:A:B:I:P:")) != -1) {
            switch (c) {
            case 'v':
                verbose++;
                dev->verbose = verbose;
                break;
            case 'b':
                sscanf(optarg, "%d", &speed);
                if (speed == 1)
                    dev->bus_speed = speed;
                else if (speed == 2)
                    dev->bus_speed = speed;
                else
                    hb_error("invalid value for bus_speed");
                break;
            case 'V':
                dev->ven_id = atoh(optarg);
                break;
            case 'P':
                sscanf(optarg, "%d", &dev->intr_prio);
                break;
            case 'I':
                sscanf(optarg, "%d", &dev->intr);
                break;
            case 'D':
                dev->dev_id = atoh(optarg);
                break;
            case 'B':
                sscanf(optarg, "%d", &dev->bar);
                break;
            case 'A':
                dev->offset = atoh(optarg);
                break;
            default:
                fprintf(stderr, "invalid arguments\n");
                return NULL;
            }
        }
    }
    return dev;
}

int check_options(hb_i2c_t *dev)
{
    int ret = 0;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        if (dev->ven_id == -1 || dev->dev_id == -1 || dev->offset == -1 || dev->bar == -1 || dev->intr == -1)
            ret = -1;
    } else {
        ret = -1;
    }
    return ret;
}

int hb_i2c_set_slave_addr(void *hdl, unsigned int addr, unsigned int fmt)
{
    hb_i2c_t *dev = hdl;
    int ret = -1;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        if (fmt == I2C_ADDRFMT_7BIT || fmt == I2C_ADDRFMT_10BIT) {
            dev->slave_addr = addr;
            dev->slave_fmt = fmt;
            ret = 0;
        } else {
            errno = EINVAL;
            hb_error("invalid slave address format");
        }
    }
    return ret;
}

int hb_i2c_version_info(i2c_libversion_t *version)
{
    int ret = -1;

    if (version != NULL) {
        version->major = I2CLIB_VERSION_MAJOR;
        version->minor = I2CLIB_VERSION_MINOR;
        version->revision = I2CLIB_REVISION;
        hb_info("driver-version: %d.%d.d", I2CLIB_VERSION_MAJOR, I2CLIB_VERSION_MINOR, I2CLIB_REVISION);
        ret = 0;
    }
    return ret;
}
