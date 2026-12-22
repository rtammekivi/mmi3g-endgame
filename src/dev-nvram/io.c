#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/neutrino.h>
#include "dev-nvram.h"

int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    int ret;
    int nbytes;

    if (ctp == NULL || msg == NULL || ocb == NULL) {
        TRACE_ERROR("io_devctl: NULL pointer argument given");
        exit(1);
    }
    if ((ret = iofunc_devctl_default(ctp, msg, ocb)) != _RESMGR_DEFAULT) {
        TRACE_ERROR("io_devctl received dcmd=0x%x", msg->i.dcmd);
        return ret;
    }
    switch (msg->i.dcmd) {
    case NVRAM_DEVCTL_SLEEP:
        TRACE_DEBUG("io_devctl received dcmd=NVRAM_DEVCTL_SLEEP");
        if (fill_guard() == -1) {
            TRACE_ERROR("Could not fill guard RAM with test pattern");
            TRACE_ERROR("don't sleep !!!!!!!");
            return EIO;
        }
        if (selfrefresh() != 0)
            TRACE_ERROR("Activating selfrefresh failed");
        return EIO;
    case NVRAM_DEVCTL_SRSTAT:
        TRACE_DEBUG("io_devctl received dcmd=NVRAM_DEVCTL_SRSTAT");
        if (config.verbose > 5)
            slogf(NVRAM_SLOG_CODE, config.severity | _SLOG_DEBUG1, selfrefresh_format, progname,
                  selfrefresh_status ? selfrefresh_active : selfrefresh_inactive);
        nbytes = min(msg->i.nbytes, (int)sizeof(selfrefresh_status));
        memcpy(_DEVCTL_DATA(msg->o), &selfrefresh_status, nbytes);
        msg->o.nbytes = nbytes;
        SETIOV(ctp->iov, &msg->o, sizeof(msg->o) + nbytes);
        return _RESMGR_NPARTS(1);
    default:
        TRACE_ERROR("io_devctl received dcmd=0x%x: UNKNOWN", msg->i.dcmd);
        return ENOSYS;
    }
}

int io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    if (ctp == NULL) {
        TRACE_ERROR("io_open: NULL pointer argument given");
        exit(1);
    }
    TRACE_DEBUG("io-open received (PID %d,TID %d)", ctp->info.pid, ctp->info.tid);
    return iofunc_open_default(ctp, msg, handle, extra);
}

int io_close_ocb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb)
{
    if (ctp == NULL || ocb == NULL) {
        TRACE_ERROR("io_close_ocb: NULL pointer argument given");
        exit(1);
    }
    TRACE_DEBUG("io_close_ocb received (PID %d,TID %d)", ctp->info.pid, ctp->info.tid);
    return iofunc_close_ocb_default(ctp, reserved, ocb);
}

iofunc_ocb_t *nvram_ocb_calloc(resmgr_context_t *ctp, iofunc_attr_t *attr)
{
    if (ctp == NULL) {
        TRACE_ERROR("io_close_ocb: NULL pointer argument given");
        exit(1);
    }
    TRACE_DEBUG("nvram_ocb_calloc received (PID %d,TID %d)", ctp->info.pid, ctp->info.tid);
    return calloc(1, sizeof(iofunc_ocb_t));
}

void nvram_ocb_free(iofunc_ocb_t *ocb)
{
    TRACE_DEBUG("NVRAM:nvram_ocb_free received");
    free(ocb);
}
