#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "hb_i2c.h"
#include "hblog.h"

#define WRITE_TIMEOUT_MS 1000

int hb_fpga_i2c_wait_write(hb_i2c_t *dev)
{
    struct _pulse pulse;
    uint64_t timeout;
    int ret = I2C_STATUS_ERROR;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        timeout = WRITE_TIMEOUT_MS * 1000000ULL;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_RECEIVE, &dev->event, &timeout, NULL);
        if (MsgReceivePulse(dev->chid, &pulse, sizeof(pulse), NULL) == -1) {
            if (errno == ETIMEDOUT) {
                hb_error("i2c-write timed out for %d ms", WRITE_TIMEOUT_MS);
                dev->status = I2C_STATUS_BUSY;
                ret = dev->status;
            }
        } else {
            switch (pulse.code) {
            case PULSE_CODE_DONE:
                dev->status = I2C_STATUS_DONE;
                ret = dev->status;
                break;
            case PULSE_CODE_ERROR:
                hb_error("i2c-write received ERROR-PULSE");
                dev->status = I2C_STATUS_ERROR;
                ret = dev->status;
                break;
            case PULSE_CODE_NACK:
                hb_error("i2c-write received NACK-PULSE");
                dev->status = I2C_STATUS_NACK;
                ret = dev->status;
                break;
            default:
                hb_error("i2c-write unhandled PULSE type");
                dev->status = I2C_STATUS_ERROR;
                ret = dev->status;
                break;
            }
        }
    }
    return ret;
}

int hb_fpga_i2c_send_prepare(hb_i2c_t *dev)
{
    unsigned char addr;
    unsigned int len;
    int ret = -1;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        ret = rx_tx_buf_enabled(dev);
        if (ret != 0) {
            hb_error("rx_tx_buf_enabled() failed");
        } else {
            addr = dev->slave_addr << 1;
            len = dev->len - dev->bytecounter + 1;
            if (len <= dev->tx_fifo_size) {
                dev->regs->tx_len = len;
                if (dev->verbose > 4)
                    hb_info("FPGA_I2C_TX_LEN = %d", len);
                if (dev->stop) {
                    dev->regs->cmd_1 = dev->second_start;
                    if (dev->verbose > 4)
                        hb_info("FPGA_I2C_CMD_1 = %d", dev->second_start);
                } else {
                    dev->regs->cmd_1 = dev->second_start | FPGA_I2C_CMD_NO_STOP;
                    if (dev->verbose > 4)
                        hb_info("FPGA_I2C_CMD_1 = %d", dev->second_start | FPGA_I2C_CMD_NO_STOP);
                }
                dev->regs->tx_buffer = addr;
                while (dev->bytecounter < dev->len) {
                    dev->regs->tx_buffer = dev->buf[dev->bytecounter];
                    dev->bytecounter++;
                }
            } else {
                dev->regs->tx_len = dev->tx_fifo_size;
                if (dev->verbose > 4)
                    hb_info("FPGA_I2C_TX_LEN = %d", dev->tx_fifo_size);
                dev->regs->cmd_1 = dev->second_start | FPGA_I2C_CMD_NO_STOP;
                if (dev->verbose > 4)
                    hb_info("FPGA_I2C_CMD_1 = %d", dev->second_start | FPGA_I2C_CMD_NO_STOP);
                dev->regs->tx_buffer = addr;
                while (dev->bytecounter < dev->tx_fifo_size - 1) {
                    dev->regs->tx_buffer = dev->buf[dev->bytecounter];
                    dev->bytecounter++;
                }
            }
            if (dev->verbose > 4) {
                if (dev != NULL)
                    dump_fpga(dev);
                hb_info("FPGA_I2C_CMD_0 |= FPGA_I2_CMD_TX_START");
            }
            dev->regs->cmd_0 |= FPGA_I2C_CMD_TX_START;
            ret = 0;
        }
    }
    return ret;
}

i2c_status_t hb_i2c_send(void *hdl, void *buf, unsigned int len, unsigned int stop)
{
    hb_i2c_t *dev = hdl;
    i2c_status_t ret = I2C_STATUS_ERROR;
    unsigned int i;
    int pos;
    char *text;

    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "dev-i2c-hbfpga send start");
    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(">--- hb_i2c_send() ---->");
        if (len == 0) {
            dev->status = I2C_STATUS_DONE;
            ret = dev->status;
        } else if (buf != NULL) {
            dev->mode = CMODE_SEND;
            dev->stop = stop;
            dev->buf = buf;
            dev->len = len;
            dev->bytecounter = 0;
            dev->nack = 0;
            dev->regs->rx_len = 0;
            dev->regs->tx_len = 0;
            if (hb_fpga_i2c_send_prepare(dev) == 0) {
                dev->status = hb_fpga_i2c_wait_write(dev);
                ret = dev->status;
                dev->stop = 1;
                dev->second_start = 0;
                dev->mode = 0;
                if (dev->verbose > 1) {
                    pos = 0;
                    text = malloc(len * 3 + 1);
                    if (text != NULL) {
                        for (i = 0; i < len; i++)
                            pos += sprintf(text + pos, "%02X ", dev->buf[i]);
                        hb_info("hb_i2c_send: len=%d buf=%s", len, text);
                        free(text);
                    }
                }
            } else {
                hb_error("hb_fpga_i2c_wait_write() failed");
            }
        } else {
            hb_error("hb_i2c_send() got null-ptr for sendbuffer");
        }
        if (dev != NULL && dev->verbose > 3)
            hb_info("<--- hb_i2c_send() <----");
    } else {
        hb_error("hb_i2c_send() got null-ptr");
    }
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "dev-i2c-hbfpga send end");
    return ret;
}

int hb_i2c_driver_info(void *hdl, i2c_driver_info_t *info)
{
    int ret = 0;

    if (info != NULL) {
        info->speed_mode = I2C_SPEED_MODE_STANDARD | I2C_SPEED_MODE_FAST;
        info->addr_mode = I2C_ADDRFMT_7BIT;
    }
    return ret;
}
