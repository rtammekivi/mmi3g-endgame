#include "io_resmgr.h"

int io_writed(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
    io_obj_t *obj = ocb->attr->obj;
    char buf[0x800 + 1];
    int ret;

    LVM_TRACE(1, 28, "write %d bytes\n", msg->i.nbytes);
    ret = iofunc_write_verify(ctp, msg, ocb, NULL);
    if (ret != EOK)
        return ret;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    if (obj->write == NULL)
        return 0;
    resmgr_msgread(ctp, buf, msg->i.nbytes, sizeof(msg->i));
    ret = obj->write(obj, buf, msg->i.nbytes);
    if (ret < 0)
        return errno;
    _IO_SET_WRITE_NBYTES(ctp, ret);
    return EOK;
}
