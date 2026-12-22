#include "io_resmgr.h"

int io_lseek(resmgr_context_t *ctp, io_lseek_t *msg, RESMGR_OCB_T *ocb)
{
    io_obj_t *obj = ocb->attr->obj;
    int ret = ENOSYS;

    if (obj != NULL) {
        ret = iofunc_lseek(ctp, msg, ocb, &ocb->attr->attr);
        if (ret < 0)
            ret = errno;
    }
    obj->seek(obj, 1, &ocb->offset);
    return ret;
}
