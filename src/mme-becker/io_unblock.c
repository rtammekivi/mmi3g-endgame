#include <atomic.h>
#include <sys/neutrino.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include "mmeint.h"

struct mme_ocb {
    char pad0[0x2094];
    volatile unsigned unblock;
};

int io_unblock(resmgr_context_t *ctp, io_pulse_t *msg, struct mme_ocb *ocb)
{
    struct _msg_info info;

    if (atomic_set_value(&ocb->unblock, 2) & 1) {
        if (MsgInfo(ctp->rcvid, &info) != -1 && (info.flags & _NTO_MI_UNBLOCK_REQ)) {
            MME_LOG(1, "io_unblock", 53, 0, "Unblock called for rcvid %d.  Replying early with EINTR", ctp->rcvid);
            MsgError(ctp->rcvid, 401);
        }
        atomic_clr(&ocb->unblock, -1);
    } else {
        MME_LOG(1, "io_unblock", 65, 0, "Unblock called for rcvid %d.  Replying early with EINTR", ctp->rcvid);
    }
    return _RESMGR_NOREPLY;
}

int setup_unblocked(struct mme_ocb *ocb)
{
    if (atomic_set_value(&ocb->unblock, 1) & 2) {
        atomic_clr(&ocb->unblock, -1);
        return 1;
    }
    return 0;
}

int is_unblocked(struct mme_ocb *ocb)
{
    if (atomic_clr_value(&ocb->unblock, 1) == 0)
        return 1;
    return 0;
}
