#include "io_resmgr.h"

int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
    io_obj_t *obj = ocb->attr->obj;
    char buf[0x400];
    int nonblock;
    int nbytes;
    int ret;

    ret = iofunc_read_verify(ctp, msg, ocb, &nonblock);
    if (ret != EOK)
        return ret;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    nbytes = min(msg->i.nbytes, ctp->msg_max_size);
    if (nbytes > (int)sizeof(buf))
        nbytes = sizeof(buf);
    obj->seek(obj, 4, (long long *)&nonblock);
    obj->seek(obj, 1, &ocb->offset);
    LVM_TRACE(1, 28, "nbytes %d, io->read @ 0x%p\n", nbytes, obj->read);
    ret = obj->read(obj, buf, nbytes);
    obj->seek(obj, 2, &ocb->offset);
    if (ret >= 0) {
        LVM_TRACE(1, 35, "return %d byte of data\n", ret);
        MsgReply(ctp->rcvid, ret, buf, ret);
        return _RESMGR_NOREPLY;
    }
    LVM_TRACE(1, 43, "return error %d\n", errno);
    if (errno == -1)
        return 0;
    return errno;
}
