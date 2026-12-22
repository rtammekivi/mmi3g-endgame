#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "hb_i2c.h"
#include "hblog.h"
#include "versions.h"

static fpga_version_t fpga_version;

static inline const fpga_version_t *find_version(const fpga_version_t *v)
{
    const fpga_version_t *p;

    for (p = versions; p->type != 0; p++) {
        if (p->type == VERSION_TYPE_NUMBER) {
            if (v->major == p->major && v->minor == p->minor)
                return p;
        } else {
            if (v->year == p->year && v->month == p->month && v->day == p->day)
                return p;
        }
    }
    return NULL;
}

static inline int bcd2bin(unsigned char v)
{
    return (v & 0xf) + ((v >> 4) & 0xf) * 10;
}

int hb_fpga_i2c_chk_version(hb_i2c_t *dev)
{
    const fpga_version_t *entry;
    const char *text;
    char buf[80];
    int ret = EPROGMISMATCH;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        dev->regs->version = 0;
        fpga_version.type = dev->regs->version;
        if (fpga_version.type == VERSION_TYPE_NUMBER) {
            dev->regs->version = 1;
            fpga_version.major = dev->regs->version;
            dev->regs->version = 2;
            fpga_version.minor = dev->regs->version;
            dev->regs->version = 3;
            fpga_version.change = dev->regs->version;
            snprintf(buf, sizeof(buf), "(major/minor/change): %d.%d.%d", fpga_version.major, fpga_version.minor,
                     fpga_version.change);
        } else {
            fpga_version.day = bcd2bin(dev->regs->day);
            fpga_version.month = bcd2bin(dev->regs->month);
            fpga_version.year = bcd2bin(dev->regs->year);
            snprintf(buf, sizeof(buf), "(year/month/day): %02d.%02d.%02d", fpga_version.year, fpga_version.month,
                     fpga_version.day);
        }
        entry = find_version(&fpga_version);
        if (entry == NULL || entry->status != 0) {
            if (entry != NULL) {
                if (entry->status < 0) {
                    text = "Unsupported";
                } else {
                    text = "Deprecated";
                    ret = 0;
                }
            } else {
                text = "Unknown or incompatible";
            }
            hb_error("*** %s FPGA module version %s", text, buf);
            if (entry != NULL && entry->text != NULL)
                hb_info("*** %s", entry->text);
        } else {
            hb_info("FPGA module version %s", buf);
            ret = 0;
        }
    }
    return ret;
}

int hb_fpga_i2c_init_core(hb_i2c_t *dev)
{
    int ret = -1;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        dev->regs->int_enable = 0;
        dev->regs->cmd_0 = FPGA_I2C_CMD_RESET;
        delay(1);
        dev->regs->cmd_0 = 0;
        dev->regs->cmd_1 = 0;
        dev->regs->cmd_0 &= ~FPGA_I2C_CMD_FAST;
        dev->regs->cmd_0 &= ~FPGA_I2C_CMD_MUX;
        dev->regs->int_stat = 0;
        dev->regs->int_enable = FPGA_I2C_INT_TX | FPGA_I2C_INT_RX;
        if (dev->verbose > 4)
            dump_fpga(dev);
        ret = 0;
    }
    return ret;
}

int init_msg_hdl(hb_i2c_t *dev)
{
    int ret = -1;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        dev->chid = ChannelCreate(0);
        if (dev->chid != -1) {
            dev->coid = ConnectAttach(0, 0, dev->chid, _NTO_SIDE_CHANNEL, 0);
            if (dev->coid != -1) {
                memset(&dev->event, 0, sizeof(dev->event));
                dev->event.sigev_notify = SIGEV_UNBLOCK;
                ret = 0;
            }
        }
    }
    return ret;
}

int hb_fpga_i2c_init(hb_i2c_t *dev)
{
    int ret = EINVAL;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        ret = hb_fpga_i2c_pci_attach(dev);
        if (ret == 0) {
            ret = hb_fpga_i2c_chk_version(dev);
            if (ret == 0) {
                ret = hb_fpga_i2c_create_irq_thread(dev);
                if (ret == 0) {
                    ret = init_msg_hdl(dev);
                    if (ret == 0) {
                        ret = hb_fpga_i2c_init_core(dev);
                        if (ret == 0) {
                            dev->tx_fifo_size = dev->regs->tx_fifo_size;
                            dev->rx_fifo_size = dev->regs->rx_fifo_size;
                        }
                    }
                }
            }
        }
    }
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "dev-i2c-hbfpga init end");
    return ret;
}

int hb_fpga_i2c_create_irq_thread(hb_i2c_t *dev)
{
    int ret = -1;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        ret = pthread_attr_init(&dev->attr);
        if (ret != 0) {
            hb_error("pthread_create failed");
        } else {
            ret = pthread_attr_setdetachstate(&dev->attr, PTHREAD_CREATE_JOINABLE);
            if (ret != 0) {
                hb_error("pthread_attr_setdetachstate failed");
            } else {
                ret = pthread_create(&dev->tid, &dev->attr, hb_fpga_i2c_irq_thread, dev);
                if (ret != 0)
                    hb_error("pthread_create failed");
            }
        }
    }
    return ret;
}

int hb_fpga_i2c_destroy_irq_thread(hb_i2c_t *dev)
{
    int ret = -1;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        ret = pthread_cancel(dev->tid);
    }
    return ret;
}

int hb_fpga_i2c_irq_trigger_read(hb_i2c_t *dev)
{
    int ret = -1;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        if (dev->verbose > 4) {
            hb_info("dev->len = %d", dev->len);
            hb_info("dev->bytecounter = %d", dev->bytecounter);
        }
        dev->regs->cmd_1 = FPGA_I2C_CMD_NO_START;
        if (dev->verbose > 3)
            hb_info("FPGA_I2C_CMD_1 = 0x80");
        dev->regs->tx_len = 0;
        if (dev->len - dev->bytecounter <= dev->rx_fifo_size) {
            dev->regs->rx_len = dev->len - dev->bytecounter;
            if (dev->verbose > 4) {
                hb_info("FPGA_I2C_TX_LEN = %d", 0);
                hb_info("FPGA_I2C_RX_LEN = %d", dev->len - dev->bytecounter);
            }
        } else {
            dev->regs->cmd_1 |= FPGA_I2C_CMD_NO_STOP;
            dev->regs->rx_len = dev->rx_fifo_size;
            if (dev->verbose > 4) {
                hb_info("FPGA_I2C_TX_LEN = %d", 0);
                hb_info("FPGA_I2C_RX_LEN = %d", dev->rx_fifo_size);
            }
        }
        if (dev->verbose > 4) {
            if (dev != NULL)
                dump_fpga(dev);
            hb_info("FPGA_I2C_CMD_0 |= FPGA_I2_CMD_RX_START ");
        }
        dev->regs->cmd_0 |= FPGA_I2C_CMD_RX_START;
        ret = 0;
    } else {
        hb_error("hb_fpga_i2c_irq_trigger_read() dev is NULL");
    }
    return ret;
}

i2c_status_t handle_cmode_recv(hb_i2c_t *dev)
{
    unsigned int i;
    int ret = I2C_STATUS_ERROR;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        if (dev->nack) {
            hb_error("i2c-read: got NACK!");
            ret = I2C_STATUS_NACK;
        } else {
            if (dev->len - dev->bytecounter <= dev->rx_fifo_size) {
                while (dev->bytecounter < dev->len) {
                    dev->buf[dev->bytecounter] = dev->regs->rx_buffer;
                    if (dev->verbose > 4)
                        hb_info("dev->buf[%d]=0x%2x.", dev->bytecounter, dev->buf[dev->bytecounter]);
                    dev->bytecounter++;
                }
            } else {
                for (i = 0; i < dev->rx_fifo_size; i++) {
                    dev->buf[dev->bytecounter] = dev->regs->rx_buffer;
                    dev->bytecounter++;
                }
            }
            if (dev->len == dev->bytecounter) {
                ret = I2C_STATUS_DONE;
            } else {
                ret = hb_fpga_i2c_irq_trigger_read(dev);
                if (ret != 0) {
                    hb_error("hb_fpga_i2c_irq_trigger_read() failed");
                    ret = I2C_STATUS_ERROR;
                }
            }
        }
    } else {
        hb_error("handle_cmode_recv() dev is NULL");
    }
    return ret;
}
