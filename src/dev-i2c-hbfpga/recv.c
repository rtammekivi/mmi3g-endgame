#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "hb_i2c.h"
#include "hblog.h"

#define READ_TIMEOUT_MS 3000

int hb_fpga_i2c_wait_read(hb_i2c_t *dev)
{
    struct _pulse pulse;
    uint64_t timeout;
    int ret = I2C_STATUS_ERROR;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        timeout = READ_TIMEOUT_MS * 1000000ULL;
        TimerTimeout(CLOCK_REALTIME, _NTO_TIMEOUT_RECEIVE, &dev->event, &timeout, NULL);
        if (MsgReceivePulse(dev->chid, &pulse, sizeof(pulse), NULL) == -1) {
            if (errno == ETIMEDOUT) {
                hb_error("i2c-read timed out for %d ms", READ_TIMEOUT_MS);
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
                hb_error("i2c-read received ERROR-PULSE");
                dev->status = I2C_STATUS_ERROR;
                ret = dev->status;
                break;
            case PULSE_CODE_NACK:
                hb_error("i2c-write received NACK-PULSE");
                dev->status = I2C_STATUS_NACK;
                ret = dev->status;
                break;
            default:
                hb_error("i2c-read unhandled PULSE");
                dev->status = I2C_STATUS_ERROR;
                ret = dev->status;
                break;
            }
        }
    }
    return ret;
}

int rx_tx_buf_enabled(hb_i2c_t *dev)
{
    volatile unsigned int rx;
    volatile unsigned int tx;
    int ret = -1;

    if (dev != NULL) {
        rx = dev->regs->cmd_0 & FPGA_I2C_CMD_RX_BUF;
        tx = dev->regs->cmd_0 & FPGA_I2C_CMD_TX_BUF;
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        if (rx == FPGA_I2C_CMD_RX_BUF && tx == FPGA_I2C_CMD_TX_BUF)
            ret = 0;
        else
            hb_error("rx or tx buf not ready");
    }
    return ret;
}

int hb_fpga_i2c_read_prepare(hb_i2c_t *dev)
{
    unsigned char addr;
    int ret = -1;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        ret = rx_tx_buf_enabled(dev);
        if (ret != 0) {
            hb_error("rx_tx_buf_enabled() failed");
        } else {
            addr = (dev->slave_addr << 1) | 1;
            dev->regs->tx_len = 1;
            if (dev->verbose > 4)
                hb_info("FPGA_I2C_TX_LEN = %d", 1);
            dev->regs->tx_buffer = addr;
            if (dev->verbose > 4)
                hb_info("FPGA_I2C_TX_BUFFER = 0x%02x", addr);
            if (dev->mode & CMODE_FIRST_BYTE_LEN) {
                dev->regs->rx_len = 1;
                if (dev->verbose > 4) {
                    hb_info("CMODE_FIRST_BYTE_LEN");
                    hb_info("FPGA_I2C_RX_LEN = %d", 1);
                }
                dev->regs->cmd_1 = FPGA_I2C_CMD_NO_STOP;
            } else if (dev->rx_fifo_size < dev->len) {
                dev->regs->rx_len = dev->rx_fifo_size;
                if (dev->verbose > 4)
                    hb_info("FPGA_I2C_RX_LEN = %d", dev->rx_fifo_size);
                dev->regs->cmd_1 |= FPGA_I2C_CMD_NO_STOP;
            } else {
                dev->regs->rx_len = dev->len;
                if (dev->verbose > 4)
                    hb_info("FPGA_I2C_RX_LEN = %d", dev->len);
            }
            if (dev->verbose > 4) {
                if (dev != NULL)
                    dump_fpga(dev);
                hb_info("FPGA_I2C_CMD_0 |= FPGA_I2_CMD_RX_START | FPGA_I2_CMD_TX_START");
            }
            dev->regs->cmd_0 |= FPGA_I2C_CMD_RX_START | FPGA_I2C_CMD_TX_START;
            ret = 0;
        }
    }
    return ret;
}

i2c_status_t hb_i2c_recv(void *hdl, void *buf, unsigned int len, unsigned int stop)
{
    hb_i2c_t *dev = hdl;
    i2c_status_t ret = I2C_STATUS_ERROR;
    unsigned int i;
    int pos;
    char *text;

    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "dev-i2c-hbfpga recv start");
    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info("----> hb_i2c_recv() ---->");
        if (len == 0) {
            dev->status = I2C_STATUS_DONE;
            ret = dev->status;
        } else if (buf != NULL) {
            dev->mode |= CMODE_RECV;
            dev->buf = buf;
            dev->len = len;
            dev->bytecounter = 0;
            dev->nack = 0;
            if (dev->verbose > 4)
                dump_fpga(dev);
            dev->regs->rx_len = 0;
            dev->regs->tx_len = 0;
            if (hb_fpga_i2c_read_prepare(dev) == 0) {
                dev->status = hb_fpga_i2c_wait_read(dev);
                ret = dev->status;
                dev->mode = 0;
                dev->stop = 1;
                dev->second_start = 0;
                if (dev->verbose > 1) {
                    pos = 0;
                    text = malloc(dev->len * 3 + 1);
                    if (text != NULL) {
                        for (i = 0; i < dev->len; i++)
                            pos += sprintf(text + pos, "%02X ", dev->buf[i]);
                        hb_info("hb_i2c_recv: len=%d buf=%s", dev->len, text);
                        free(text);
                    }
                }
            } else {
                hb_error("hb_fpga_i2c_read_prepare() failed");
            }
        }
    }
    if (dev != NULL && dev->verbose > 3)
        hb_info("<--- hb_i2c_recv() <----");
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "dev-i2c-hbfpga recv end");
    return ret;
}
