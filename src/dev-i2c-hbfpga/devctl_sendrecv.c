#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "resmgr.h"
#include "unaligned.h"

static __inline__ uint32_t umax(uint32_t a, uint32_t b)
{
    return a < b ? b : a;
}

int devctl_sendrecv(resmgr_context_t *ctp, io_devctl_t *msg, i2c_ocb_t *ocb)
{
    i2c_dev_t *dev;
    i2c_sendrecv_t *hdr;
    uint32_t len;
    int nbytes;
    void *sendbuf;
    void *recvbuf;
    i2c_status_t status;

    if (ctp != NULL && msg != NULL && ocb != NULL) {
        dev = ocb->hdr.attr;
        if (msg->i.nbytes < (int)sizeof(*hdr)) {
            i2c_error("Incomplete sendrecv hdr");
            return EINVAL;
        }
        hdr = _DEVCTL_DATA(msg->i);
        len = umax(unaligned_ret32(&hdr->send_len), unaligned_ret32(&hdr->recv_len));
        if (len == 0) {
            memset(&msg->o, 0, sizeof(msg->o));
            SETIOV(&ctp->iov[0], &msg->o, sizeof(msg->o) + sizeof(*hdr));
            return _RESMGR_NPARTS(1);
        }
        if ((int)(sizeof(*hdr) + unaligned_ret32(&hdr->send_len)) > msg->i.nbytes) {
            i2c_error("Incomplete send data");
            return EINVAL;
        }
        if ((int)(sizeof(*hdr) + unaligned_ret32(&hdr->recv_len)) > msg->i.nbytes) {
            i2c_error("Receive buffer too short");
            return EINVAL;
        }
        if (sizeof(msg->i) + sizeof(*hdr) + len > ctp->msg_max_size && len > dev->buflen) {
            free(dev->buf);
            dev->buf = malloc(len);
            if (dev->buf == NULL) {
                dev->buflen = 0;
                return ENOMEM;
            }
            dev->buflen = len;
        }
        if (sizeof(msg->i) + sizeof(*hdr) + unaligned_ret32(&hdr->send_len) > ctp->msg_max_size) {
            nbytes = resmgr_msgread(ctp, dev->buf, unaligned_ret32(&hdr->send_len), sizeof(msg->i) + sizeof(*hdr));
            if (nbytes < 0)
                return errno;
            if (nbytes < (int)unaligned_ret32(&hdr->send_len))
                return EFAULT;
            sendbuf = dev->buf;
        } else {
            sendbuf = hdr + 1;
        }
        if (sizeof(msg->o) + sizeof(*hdr) + unaligned_ret32(&hdr->recv_len) > ctp->msg_max_size)
            recvbuf = dev->buf;
        else
            recvbuf = hdr + 1;
        SETIOV(&ctp->iov[0], &msg->o, sizeof(msg->o) + sizeof(*hdr));
        SETIOV(&ctp->iov[1], recvbuf, unaligned_ret32(&hdr->recv_len));
        if (dev->bus_speed != ocb->bus_speed) {
            if (dev->mfuncs.set_bus_speed(dev->hdl, ocb->bus_speed, NULL) == -1) {
                i2c_error("Bad bus speed: %d: %s", ocb->bus_speed, strerror(errno));
                return EIO;
            }
            dev->bus_speed = ocb->bus_speed;
        }
        if (dev->mfuncs.set_slave_addr(dev->hdl, unaligned_ret32(&hdr->slave.addr),
                                       unaligned_ret32(&hdr->slave.fmt)) == -1) {
            i2c_error("Bad slave address: %x (%s): %s", unaligned_ret32(&hdr->slave.addr),
                      unaligned_ret32(&hdr->slave.fmt) == I2C_ADDRFMT_7BIT ? "7-bit" : "10-bit", strerror(errno));
            return EIO;
        }
        if (unaligned_ret32(&hdr->send_len)) {
            status = dev->mfuncs.send(dev->hdl, sendbuf, unaligned_ret32(&hdr->send_len), 0);
            if (status != I2C_STATUS_DONE) {
                if (!(status & I2C_STATUS_DONE))
                    i2c_error("Master send did not terminate");
                if (status & I2C_STATUS_NACK)
                    i2c_error("Master send NACK");
                if (status & I2C_STATUS_ARBL)
                    i2c_error("Master send ARBL");
                if (status & I2C_STATUS_BUSY)
                    i2c_error("Master send BUSY");
                return EIO;
            }
            dev->hdr.flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
        }
        if (unaligned_ret32(&hdr->recv_len)) {
            status =
                dev->mfuncs.recv(dev->hdl, recvbuf, unaligned_ret32(&hdr->recv_len), unaligned_ret32(&hdr->stop));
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
        }
        memset(&msg->o, 0, sizeof(msg->o));
        msg->o.ret_val = unaligned_ret32(&hdr->recv_len);
        msg->o.nbytes = sizeof(*hdr) + unaligned_ret32(&hdr->recv_len);
        return _RESMGR_NPARTS(2);
    }
    return -1;
}
