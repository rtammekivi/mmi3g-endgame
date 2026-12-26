#include <errno.h>
#include "hddmgr.h"

int hddMgrOpen(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    if (ctp == NULL || msg == NULL || handle == NULL)
        return ENOSYS;
    return iofunc_open_default(ctp, msg, &((hddmgr_t *)handle)->attr, extra);
}

int hddMgrRead(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
    int nonblock;
    int status;
    int ret;

    if (ctp == NULL || msg == NULL || ocb == NULL) {
        ret = ENOSYS;
    } else {
        status = iofunc_read_verify(ctp, msg, ocb, &nonblock);
        if (status != EOK) {
            ret = status;
        } else {
            _IO_SET_READ_NBYTES(ctp, 0);
            ret = _RESMGR_NPARTS(0);
        }
    }
    return ret;
}

int hddMgrWrite(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
    return ENOSYS;
}

int hddMgrCloseOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
    if (ctp == NULL || ocb == NULL)
        return ENOSYS;
    iofunc_notify_remove(ctp, ((hddmgr_t *)ocb->hdr.attr->attr.mount)->notify);
    return iofunc_close_ocb_default(ctp, reserved, ocb);
}

int hddMgrNotify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb)
{
    if (ctp == NULL || msg == NULL || ocb == NULL)
        return ENOSYS;
    return iofunc_notify(ctp, msg, ((hddmgr_t *)ocb->hdr.attr->attr.mount)->notify, _NOTIFY_COND_OUTPUT | _NOTIFY_COND_INPUT, NULL, NULL);
}

int hddMgrStat(resmgr_context_t *ctp, io_stat_t *msg, RESMGR_OCB_T *ocb)
{
    if (ctp == NULL || msg == NULL || ocb == NULL)
        return ENOSYS;
    return iofunc_stat_default(ctp, msg, ocb);
}
