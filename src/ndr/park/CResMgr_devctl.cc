/* asmtree-syms: _ZN9CTransTelC1EiPKv=0x08064a00 _ZN9CTransTelD1Ev=0x08064a24 */
#include <devctl.h>
#include <sys/neutrino.h>

class CIOS {
public:
    static CIOS *instance() __asm__("FUN_08049ea8");
    int iosWrite(int id, int type, int len, const void *data) __asm__("FUN_08049f3c");
    int iosRead(int id, int type, int len, const void *data, void **out) __asm__("FUN_0804a830");
    int f_ae80() __asm__("FUN_0804ae80");
    int f_aec4(int len, const void *data) __asm__("FUN_0804aec4");
};

class CTransTel {
public:
    CTransTel(int len, const void *data);
    virtual ~CTransTel();
    int id() __asm__("FUN_08064ad4");
    int type() __asm__("FUN_08064b60");
    int len() __asm__("FUN_08064c50");
    void *payload() __asm__("FUN_08064c30");
    int setPayload(int n, const void *data) __asm__("FUN_08064b90");

    int mLen;
    char *mData;
};

int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_08082d3c");

int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, iofunc_ocb_t *ocb)
{
    void *buf = 0;
    int r = iofunc_devctl_default(ctp, msg, ocb);
    if (r != _RESMGR_DEFAULT)
        return r;
    int ret = 0;
    if ((int)msg->i.nbytes > (int)ctp->msg_max_size)
        return 240;
    int *data = (int *)_DEVCTL_DATA(msg->i);
    int len;
    switch (msg->i.dcmd) {
    case 0xc0040502:
        len = CIOS::instance()->iosWrite(data[0], data[1], data[2], &data[3]);
        data[2] = len;
        ret = len;
        break;
    case 0xc0040503:
        len = CIOS::instance()->iosRead(data[0], data[1], data[2], &data[3], &buf);
        if ((buf != 0 && len > 0) != 0) {
            memcpy(data, buf, len);
            ret = len;
        } else {
            CTrace::instance();
            CTrace::point(0x578, 15);
            CTrace::log(2, "devctl_ios_read_old failed, id(%08x), bytesRead(%d)", data[0], len);
        }
        break;
    case 0xc0040504:
        len = CIOS::instance()->iosRead(data[0], data[1], data[2], &data[3], &buf);
        if ((buf != 0 && len > 0) != 0) {
            memcpy(&data[1], buf, len);
            len += 4;
            ret = len;
        } else {
            CTrace::instance();
            CTrace::point(0x578, 15);
            CTrace::log(2, "devctl_ios_read failed, id(%08x), bytesRead(%d)", data[0], len);
        }
        break;
    case 0xc0040505:
        len = CIOS::instance()->f_ae80();
        ret = len;
        break;
    case 0xc0040506:
        r = CIOS::instance()->f_aec4(data[2], &data[3]);
        len = data[2] + 12;
        ret = len;
        if (r == -1)
            data[2] = -1;
        break;
    case 0xc0040507: {
        CTransTel t(msg->i.nbytes, data);
        len = CIOS::instance()->iosWrite(t.id(), t.type(), t.len(), t.payload());
        ret = len;
        break;
    }
    case 0xc0040508: {
        CTransTel t(msg->i.nbytes, data);
        len = CIOS::instance()->iosRead(t.id(), t.type(), t.len(), t.payload(), &buf);
        if ((buf != 0 && len > 0) != 0) {
            t.setPayload(len, buf);
            len = t.mLen;
            memcpy(data, t.mData, len);
            ret = len;
        } else {
            CTrace::instance();
            CTrace::point(0x578, 15);
            CTrace::log(2, "devctl_sis_read failed (no data) id(%08x), bytesRead(%d)", t.id(), len);
        }
        break;
    }
    case 0xc004050a: {
        CTransTel t(msg->i.nbytes, data);
        CIOS::instance()->f_aec4(t.len(), t.payload());
        len = msg->i.nbytes;
        memcpy(data, t.mData, len);
        ret = len;
        break;
    }
    default:
        return ENOSYS;
    }
    memset(&msg->o, 0, sizeof(msg->o));
    msg->o.ret_val = ret;
    msg->o.nbytes = len;
    ctp->iov[0].iov_base = &msg->o;
    ctp->iov[0].iov_len = sizeof(msg->o) + len;
    return _RESMGR_NPARTS(1);
}
