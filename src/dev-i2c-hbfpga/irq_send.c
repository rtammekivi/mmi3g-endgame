#include "hb_i2c.h"
#include "hblog.h"

i2c_status_t handle_cmode_send(hb_i2c_t *dev)
{
    int ret = I2C_STATUS_ERROR;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        if (dev->nack) {
            hb_error("i2c-write: got NACK!");
            ret = I2C_STATUS_NACK;
            return ret;
        }
        if (dev->len == dev->bytecounter) {
            ret = I2C_STATUS_DONE;
        } else {
            ret = hb_fpga_i2c_irq_trigger_write(dev);
            if (ret != 0) {
                hb_error("hb_fpga_i2c_irq_trigger_write() failed");
                ret = I2C_STATUS_ERROR;
            }
        }
    }
    return ret;
}

i2c_status_t handle_first_byte_len_mode(hb_i2c_t *dev)
{
    unsigned int len;
    int ret = I2C_STATUS_ERROR;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        dev->mode = CMODE_RECV;
        if (dev->nack) {
            hb_error("handle_first_byte_len_mode: got NACK!");
            ret = I2C_STATUS_NACK;
        } else {
            len = (dev->buf[dev->bytecounter] = dev->regs->rx_buffer);
            dev->bytecounter++;
            len++;
            if (dev->len >= len)
                dev->len = len;
            if (dev->len == dev->bytecounter) {
                hb_warning("got a zero-val for length");
                ret = I2C_STATUS_DONE;
            } else {
                ret = hb_fpga_i2c_irq_trigger_read(dev);
                if (ret != 0) {
                    hb_error("handle_first_byte_len_mode: hb_fpga_i2c_irq_trigger_read() failed");
                    ret = I2C_STATUS_ERROR;
                }
            }
        }
    } else {
        hb_error("handle_first_byte_len_mode() dev is NULL");
    }
    return ret;
}
