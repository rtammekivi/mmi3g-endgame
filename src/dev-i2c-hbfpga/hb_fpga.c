#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <hw/pci.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include "hb_i2c.h"
#include "hblog.h"

#define VERSION_TYPE_NUMBER 15

typedef struct {
    unsigned char type;
    unsigned char major;
    unsigned char minor;
    unsigned char change;
    unsigned char year;
    unsigned char month;
    unsigned char day;
    int status;
    const char *text;
} fpga_version_t;

static const fpga_version_t versions[] = {
    { 1, 0, 0, 0, 5, 12, 9, -1, "this is a fusty, really buggy and out-of-date version...contact FPGA-integrator" },
    { 2, 0, 0, 0, 6, 1, 11, 1, "version is out of date and contains errors" },
    { 2, 0, 0, 0, 6, 1, 27, 1, "version is out of date and contains errors" },
    { 3, 0, 0, 0, 6, 2, 16, 0, " " },
    { 15, 0, 0, 1, 0, 0, 0, 0, "version is out of date" },
    { 15, 0, 1, 0, 0, 0, 0, 0, " " },
    { 15, 0, 3, 2, 0, 0, 0, 0, " " }
};

static fpga_version_t fpga_version;

int hb_fpga_i2c_pci_attach(hb_i2c_t *dev)
{
    struct pci_dev_info info;
    void *handle;
    void *addr;
    int pci;
    int err;
    int ret = EIO;

    errno = 0;
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "hb_fpga_i2c_pci_attach start");
    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        pci = pci_attach(0);
        if (pci == -1) {
            hb_error("pci_attach failed");
        } else {
            memset(&info, 0, sizeof(info));
            info.VendorId = dev->ven_id;
            info.DeviceId = dev->dev_id;
            handle = pci_attach_device(NULL, PCI_INIT_ALL | PCI_SEARCH_VENDEV | PCI_SHARE, 0, &info);
            if (handle == NULL) {
                err = errno;
                printf("The error generated was %d\n", err);
                printf("That means: %s\n", strerror(err));
                hb_error("pci_attach_device failed");
                pci_detach(pci);
            } else {
                addr = mmap_device_memory(NULL, 0x1000, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_PHYS | MAP_SHARED,
                                          info.CpuBaseAddress[0] + dev->offset);
                if (addr == MAP_FAILED) {
                    hb_error("mmap_device_memory failed");
                    pci_detach(pci);
                } else {
                    dev->regs = addr;
                    ret = 0;
                }
            }
        }
    }
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "hb_fpga_i2c_pci_attach end");
    return ret;
}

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

int hb_fpga_i2c_irq_trigger_write(hb_i2c_t *dev)
{
    unsigned int i;
    int ret = -1;

    if (dev != NULL) {
        if (dev->verbose > 3)
            hb_info(__FUNCTION__);
        if (dev->verbose > 4) {
            hb_info("dev->len = %d", dev->len);
            hb_info("dev->bytecounter = %d", dev->bytecounter);
        }
        if (dev->len - dev->bytecounter <= dev->tx_fifo_size) {
            dev->regs->rx_len = 0;
            dev->regs->tx_len = dev->len - dev->bytecounter;
            if (dev->verbose > 4) {
                hb_info("FPGA_I2C_RX_LEN = %d", 0);
                hb_info("FPGA_I2C_TX_LEN = %d", dev->len - dev->bytecounter);
            }
            if (dev->stop)
                dev->regs->cmd_1 = FPGA_I2C_CMD_NO_START;
            else
                dev->regs->cmd_1 = FPGA_I2C_CMD_NO_START | FPGA_I2C_CMD_NO_STOP;
            while (dev->bytecounter < dev->len) {
                dev->regs->tx_buffer = dev->buf[dev->bytecounter];
                dev->bytecounter++;
            }
        } else {
            i = 0;
            dev->regs->rx_len = 0;
            dev->regs->tx_len = dev->tx_fifo_size;
            dev->regs->cmd_1 = FPGA_I2C_CMD_NO_START | FPGA_I2C_CMD_NO_STOP;
            for (i = 0; i < dev->tx_fifo_size; i++) {
                dev->regs->tx_buffer = dev->buf[dev->bytecounter];
                dev->bytecounter++;
            }
            if (dev->verbose > 4) {
                hb_info("FPGA_I2C_TX_LEN = %d", dev->tx_fifo_size);
                hb_info("FPGA_I2C_RX_LEN = %d", 0);
            }
        }
        if (dev->verbose > 4) {
            if (dev != NULL)
                dump_fpga(dev);
            hb_info("FPGA_I2C_CMD_0 |= FPGA_I2_CMD_RX_START ");
        }
        dev->regs->cmd_0 |= FPGA_I2C_CMD_TX_START;
        ret = 0;
    } else {
        hb_error("hb_fpga_i2c_irq_trigger_write() dev is NULL");
    }
    return ret;
}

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

void *hb_fpga_i2c_irq_thread(void *arg)
{
    hb_i2c_t *dev = arg;
    struct sigevent event;
    int status;
    int code;
    int prio;

    memset(&event, 0, sizeof(event));
    event.sigev_notify = SIGEV_INTR;
    if (dev == NULL)
        return NULL;
    if (dev->verbose > 3)
        hb_info(__FUNCTION__);
    dev->iid = InterruptAttachEvent(dev->intr, &event, _NTO_INTR_FLAGS_TRK_MSK);
    prio = setprio(0, dev->intr_prio);
    if (prio == -1)
        hb_error("%s: Setting priority to %d failed <%s>, staying at prio %d", __FUNCTION__, dev->intr_prio,
                 strerror(errno), prio);
    for (;;) {
        code = -1;
        if (dev != NULL) {
            if (dev->verbose > 3)
                hb_info("InterruptWait...");
            if (InterruptWait(0, NULL) == -1)
                hb_error("InterruptWait: %s", strerror(errno));
            if (dev->regs->int_stat != 0) {
                if (dev->verbose > 3)
                    hb_info("---> hb_fpga_i2c_irq_thread() ----->");
                if (dev->regs->cmd_0 & FPGA_I2C_CMD_NACK)
                    dev->nack = 1;
                else
                    dev->nack = 0;
                dev->regs->int_stat = 0;
                dev->regs->cmd_1 = 0;
                if (dev->verbose > 4) {
                    hb_info("FPGA_I2C_INT_CLEAR = 0");
                    hb_info("FPGA_I2C_CMD_1 = 0 ");
                }
                switch (dev->mode) {
                case CMODE_RECV | CMODE_FIRST_BYTE_LEN:
                    status = handle_first_byte_len_mode(dev);
                    break;
                case CMODE_RECV:
                    status = handle_cmode_recv(dev);
                    break;
                case CMODE_SEND:
                    status = handle_cmode_send(dev);
                    break;
                default:
                    hb_error("*unhandled device mode in irq context");
                    status = 0x100;
                    break;
                }
                switch (status) {
                case 0:
                    break;
                case I2C_STATUS_DONE:
                    code = PULSE_CODE_DONE;
                    break;
                case I2C_STATUS_ERROR:
                    code = PULSE_CODE_ERROR;
                    break;
                case I2C_STATUS_NACK:
                    code = PULSE_CODE_NACK;
                    break;
                default:
                    code = PULSE_CODE_ERROR;
                    break;
                }
                if (status != 0) {
                    if (MsgSendPulse(dev->coid, dev->intr_prio, code, 0) == -1)
                        hb_error("MsgSendPulse: %s", strerror(errno));
                }
            }
            if (InterruptUnmask(dev->intr, dev->iid) == -1)
                hb_error("InterruptUnmask: %s", strerror(errno));
            if (dev != NULL && dev->verbose > 3)
                hb_info("<--- hb_fpga_i2c_irq_thread() <----");
        }
    }
    return NULL;
}
