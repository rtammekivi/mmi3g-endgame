#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "resmgr.h"
#include "unaligned.h"

int devctl_recv(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb)
{
    i2c_dev_t *dev;
    void *buf;
    i2c_status_t status;
    int hdrlen;
    uint32_t len;
    void *data;
    i2c_addr_t *slave;
    i2c_masterhdr_t *mhdr;
    int nparts = 1;
    int nbytes;
    i2c_recv_t *hdr;
    uint32_t stop;

    if (ctp != NULL && msg != NULL && ocb != NULL) {
        dev = ocb->hdr.attr;
        data = _DEVCTL_DATA(msg->i);
        if (msg->i.dcmd == DCMD_I2C_MASTER_RECV) {
            if (msg->i.nbytes < (int)sizeof(*mhdr)) {
                i2c_error("Incomplete receive hdr");
                return EINVAL;
            }
            mhdr = data;
            hdrlen = 0;
            len = unaligned_ret32(&mhdr->len);
            stop = unaligned_ret32(&mhdr->stop);
            slave = &ocb->slave;
        } else {
            if (msg->i.nbytes < (int)sizeof(*hdr)) {
                i2c_error("Incomplete receive hdr");
                return EINVAL;
            }
            hdr = data;
            hdrlen = sizeof(*hdr);
            len = unaligned_ret32(&hdr->len);
            stop = unaligned_ret32(&hdr->stop);
            slave = &hdr->slave;
        }
        if (len == 0) {
            memset(&msg->o, 0, sizeof(msg->o));
            SETIOV(&ctp->iov[0], &msg->o, sizeof(msg->o) + hdrlen);
            return _RESMGR_NPARTS(1);
        }
        nbytes = hdrlen + len;
        if ((int)(hdrlen + len) > msg->i.nbytes) {
            i2c_error("Receive buffer too short");
            return EINVAL;
        }
        if (nbytes + sizeof(msg->o) > ctp->msg_max_size) {
            if (len > dev->buflen) {
                dev->buflen = len;
                free(dev->buf);
                dev->buf = malloc(dev->buflen);
                if (dev->buf == NULL) {
                    dev->buflen = 0;
                    return ENOMEM;
                }
            }
            nparts = 2;
            SETIOV(&ctp->iov[0], &msg->o, sizeof(msg->o) + hdrlen);
            SETIOV(&ctp->iov[1], dev->buf, len);
            buf = dev->buf;
        } else {
            buf = (char *)msg + sizeof(msg->o) + hdrlen;
            SETIOV(&ctp->iov[0], &msg->o, nbytes + sizeof(msg->o));
        }
        if (dev->bus_speed != ocb->bus_speed) {
            if (dev->mfuncs.set_bus_speed(dev->hdl, ocb->bus_speed, NULL) == -1) {
                i2c_error("Bad bus speed: %d: %s", ocb->bus_speed, strerror(errno));
                return EIO;
            }
            dev->bus_speed = ocb->bus_speed;
        }
        if (dev->mfuncs.set_slave_addr(dev->hdl, unaligned_ret32(&slave->addr), unaligned_ret32(&slave->fmt)) == -1) {
            i2c_error("Bad slave address: %x (%s): %s", unaligned_ret32(&slave->addr),
                      unaligned_ret32(&slave->fmt) == I2C_ADDRFMT_7BIT ? "7-bit" : "10-bit", strerror(errno));
            return EIO;
        }
        status = dev->mfuncs.recv(dev->hdl, buf, len, stop);
        if (status != I2C_STATUS_DONE) {
            if (!(status & I2C_STATUS_DONE))
                i2c_error("Master receive did not terminate");
            if (status & I2C_STATUS_NACK)
                i2c_error("Master receive NACK");
            if (status & I2C_STATUS_ARBL)
                i2c_error("Master receive ARBL");
            if (status & I2C_STATUS_BUSY)
                i2c_error("Master receive BUSY");
            return EIO;
        }
        dev->hdr.flags |= IOFUNC_ATTR_ATIME;
        memset(&msg->o, 0, sizeof(msg->o));
        msg->o.ret_val = len;
        msg->o.nbytes = nbytes;
        return _RESMGR_NPARTS(nparts);
    }
    return -1;
}
