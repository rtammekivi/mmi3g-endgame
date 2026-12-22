#include "videoctrl.h"

int unblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb)
{
    int ret;

    if ((ret = iofunc_unblock_default(ctp, msg, ocb)) != _RESMGR_DEFAULT)
        return ret;
    return _RESMGR_DEFAULT;
}
