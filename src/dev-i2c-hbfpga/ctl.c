#include <errno.h>
#include <string.h>
#include "hb_i2c.h"
#include "hblog.h"

#define DCMD_I2C_READ_SERIAL_CDROM __DIOTF(_DCMD_I2C, 20, serial_cdrom_t)
#define DCMD_I2C_SET_FIRST_BYTE_LEN __DION(_DCMD_I2C, 21)
#define DCMD_I2C_SET_SECOND_START __DIOT(_DCMD_I2C, 22, unsigned int)
#define DCMD_I2C_SET_MUX __DIOT(_DCMD_I2C, 23, unsigned int)
#define DCMD_I2C_GET_MUX __DIOTF(_DCMD_I2C, 24, unsigned int)

int hb_i2c_ctl(void *hdl, int cmd, void *msg, int msglen, int *nbytes, int *info)
{
    hb_i2c_t *dev = hdl;
    unsigned int value = 0;
    int ret = -1;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        switch (cmd) {
        case DCMD_I2C_READ_SERIAL_CDROM:
            ret = devctl_read_serial_cdrom(dev, msg, nbytes);
            break;
        case DCMD_I2C_SET_FIRST_BYTE_LEN:
            dev->mode |= CMODE_FIRST_BYTE_LEN;
            ret = 0;
            break;
        case DCMD_I2C_SET_SECOND_START:
            if (msg != NULL)
                value = *(unsigned int *)msg;
            if (value < 32) {
                dev->second_start = value;
                ret = 0;
            } else {
                hb_error("invalid value for 2nd start bit: %", value);
                ret = EINVAL;
            }
            break;
        case DCMD_I2C_SET_MUX:
            if (msg != NULL) {
                value = *(unsigned int *)msg;
                if (value == 0) {
                    dev->regs->cmd_0 &= ~FPGA_I2C_CMD_MUX;
                    dev->mux = value;
                    ret = 0;
                } else if (value == 1) {
                    dev->regs->cmd_0 |= FPGA_I2C_CMD_MUX;
                    dev->mux = value;
                    ret = 0;
                } else {
                    hb_error("invalid mux-val: %", value);
                    ret = EINVAL;
                }
            }
            break;
        case DCMD_I2C_GET_MUX:
            ret = 0;
            break;
        default:
            hb_error("unknown devctl");
            ret = EINVAL;
            break;
        }
    }
    return ret;
}
