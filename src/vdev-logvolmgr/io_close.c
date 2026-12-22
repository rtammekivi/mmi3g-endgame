#include <stdlib.h>
#include "io_resmgr.h"

int io_close(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
    io_obj_t *obj = ocb->attr->obj;
    int ret;

    LVM_TRACE(1, 22, "attempting to close ocb..\n");
    if (obj->close != NULL)
        obj->close(obj);
    else
        free(obj);
    LVM_TRACE(2, 34, "ocb default closing\n");
    ret = iofunc_close_ocb_default(ctp, reserved, ocb);
    free(ocb->attr);
    return ret;
}
