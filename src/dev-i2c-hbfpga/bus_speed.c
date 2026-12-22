#include <string.h>
#include "hb_i2c.h"
#include "hblog.h"

int hb_i2c_set_bus_speed(void *hdl, unsigned int speed, unsigned int *ospeed)
{
    hb_i2c_t *dev = hdl;
    int ret = -1;

    if (dev != NULL) {
        if (I2C_SPEED_STANDARD == speed) {
            if (dev->verbose > 3)
                hb_info("hb_i2c_set_bus_speed( I2C_SPEED_STANDARD )");
            dev->regs->cmd_0 &= ~FPGA_I2C_CMD_FAST;
            dev->bus_speed = 1;
            if (ospeed != NULL)
                *ospeed = dev->bus_speed;
            ret = 0;
        } else if (I2C_SPEED_FAST == speed) {
            if (dev->verbose > 3)
                hb_info("hb_i2c_set_bus_speed( HB_I2C_SPEED_FAST )");
            dev->regs->cmd_0 |= FPGA_I2C_CMD_FAST;
            dev->bus_speed = 2;
            if (ospeed != NULL)
                *ospeed = dev->bus_speed;
            ret = 0;
        } else {
            hb_error("unsupported bus_speed value");
        }
    }
    return ret;
}
