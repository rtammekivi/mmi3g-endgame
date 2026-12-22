#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include <unistd.h>

#include "hblog.h"
#include "layermanager.h"
#include "resmgr.h"

int unblockHandler(resmgr_context_t *ctp, io_pulse_t *msg, iofunc_ocb_t *ocb)
{
    int status = iofunc_unblock_default(ctp, msg, ocb);
    int rcvid = ctp->rcvid;

    if (pendingReplies != NULL) {
        int i;
        for (i = 0; i <= pendingReplies->last; i++) {
            if (pendingReplies->values[i] == rcvid) {
                intMapRemove(pendingReplies, pendingReplies->keys[i]);
                break;
            }
        }
    }
    if (status == _RESMGR_DEFAULT)
        status = EINTR;
    return status;
}

#define REPLY(type) \
    (msg->o.nbytes = nbytes, SETIOV(ctp->iov, &msg->o, sizeof(msg->o) + sizeof(type)), _RESMGR_NPARTS(1))

int devCtlHandler(resmgr_context_t *ctp, io_devctl_t *msg, iofunc_ocb_t *ocb)
{
    int status;
    int ret = EINVAL;
    void *data;
    int nbytes;

    if ((status = iofunc_devctl_default(ctp, msg, ocb)) != _RESMGR_DEFAULT)
        return status;
    data = _DEVCTL_DATA(msg->i);
    if (data == NULL)
        return EINVAL;
    nbytes = msg->i.nbytes;
    switch ((unsigned)msg->i.dcmd) {
    case DCMD_LMGR_REGISTER_DISPLAYABLE:
        if (nbytes == sizeof(tRegisterDisplayable)) {
            tRegisterDisplayable *args = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrRegisterDisplayable %d %d %d %d", args->cid, args->w, args->h,
                        args->flags);
            args->success = addDisplayable(args->cid, args->w, args->h, args->flags);
            ret = REPLY(tRegisterDisplayable);
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_SHOW_DISPLAYABLES:
        if (nbytes >= (int)sizeof(tShowDisplayables)) {
            tShowDisplayables *args = data;
            if (debugOutput) {
                unsigned i;
                hb_info("devCtlHandler: lmgrShowDisplayables [cids] %d %d", args->size, args->displayNumber);
                for (i = 0; i < args->size; i++)
                    hb_info("                                    %d", args->cids[i]);
            }
            showDisplayables(args->cids, args->size, args->displayNumber);
            ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_UNREGISTER_DISPLAYABLE:
        if (nbytes == sizeof(int)) {
            int *cid = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrUnregisterDisplayable %d", *cid);
            removeDisplayable(*cid, 0);
            ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_RESIZE_DISPLAYABLE:
        if (nbytes == sizeof(tResizeDisplayable)) {
            tResizeDisplayable *args = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrResizeDisplayable %d %d %d", args->cid, args->w, args->h);
            resizeDisplayable(args->cid, args->w, args->h);
            ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_GET_VFB:
        if (nbytes == sizeof(tGetVfb)) {
            tGetVfb *args = data;
            char text[32];
            strcpy(text, "Get VFB ");
            itoa(args->cid, text + strlen(text), 10);
            TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, text);
            if (debugOutput)
                hb_info("devCtlHandler: lmgrGetVfb %d [SurfaceData]", args->cid);
            args->sid = getVirtualFrameBufferId(args->cid, &args->alpha_sid, &args->uniqueId);
            ret = REPLY(tGetVfb);
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_UPDATE_VFB:
        if (nbytes == sizeof(int)) {
            int *cid = data;
            char text[32];
            int synchronous;
            strcpy(text, "Update VFB ");
            itoa(*cid, text + strlen(text), 10);
            TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, text);
            synchronous = setDisplayableUpdateReady(*cid, ctp->rcvid);
            if (debugOutput)
                hb_info("devCtlHandler: lmgrUpdateVfb %d", *cid);
            flushDisplayable(*cid);
            replyPending(*cid);
            if (synchronous && getDisplayableSyncState(*cid) != 1)
                ret = _RESMGR_NOREPLY;
            else
                ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_GET_VERSION:
        if (nbytes == sizeof(tVersion)) {
            tVersion *args = data;
            args->majorVersion = 1;
            args->minorVersion = 1;
            args->patchVersion = 1;
            ret = REPLY(tVersion);
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_LOCK_DISPLAY:
        if (nbytes == sizeof(int)) {
            int *index = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrLockDisplay %d", *index);
            mergeAll(*index);
            ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_UNLOCK_DISPLAY:
        if (nbytes == sizeof(int)) {
            int *index = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrUnlockDisplay %d", *index);
            separateLayers(*index);
            ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_SET_OPACITY:
        if (nbytes == sizeof(tValue)) {
            tValue *args = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrSetOpacity %d %d %d", args->cid, args->value, args->displayNumber);
            setDisplayableOpacity(args->cid, args->value, args->displayNumber);
            ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_SET_DESTINATION_VIEWPORT:
        if (nbytes == sizeof(tDestinationViewport)) {
            tDestinationViewport *args = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrSetDestinationViewport %d %d %d %d %d %d", args->cid, args->dvx,
                        args->dvy, args->dvw, args->dvh, args->displayNumber);
            setDisplayableDestinationViewport(args->cid, args->dvx, args->dvy, args->dvw, args->dvh,
                                              args->displayNumber);
            ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_SET_SOURCE_VIEWPORT:
        if (nbytes == sizeof(tSourceViewport)) {
            tSourceViewport *args = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrSetSourceViewport %d %d %d %d %d", args->cid, args->svx, args->svy,
                        args->svw, args->svh);
            setDisplayableSourceViewport(args->cid, args->svx, args->svy, args->svw, args->svh);
            ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_GET_DIMENSION:
        if (nbytes == sizeof(tDimension)) {
            tDimension *args = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrGetDimension %d [DisplayableData]", args->cid);
            getDisplayableSize(args->cid, &args->w, &args->h);
            ret = REPLY(tDimension);
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_SCREENSHOT:
        if (nbytes >= (int)sizeof(tScreenshot)) {
            tScreenshot *args = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrScreenshot %d %s", args->displayNumber, args->filename);
            snapshotDisplay(args->displayNumber, args->filename);
            ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_UPDATE_VFB_RECT:
        if (nbytes == sizeof(tUpdateRect)) {
            tUpdateRect *args = data;
            int synchronous = setDisplayableUpdateReady(args->cid, ctp->rcvid);
            if (debugOutput)
                hb_info("devCtlHandler: lmgrUpdateVfbRect %d %d %d %d %d", args->cid, args->x, args->y, args->w,
                        args->h);
            flushDisplayableRegion(args->cid, args->x, args->y, args->w, args->h);
            replyPending(args->cid);
            if (synchronous && getDisplayableSyncState(args->cid) != 1)
                ret = _RESMGR_NOREPLY;
            else
                ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_DEBUG_UPDATE_VFB:
        if (nbytes == sizeof(int)) {
            int *cid = data;
            int rcvid = ctp->rcvid;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrDebugUpdateVFB %d", *cid);
            intMapSet(pendingReplies, *cid, rcvid);
            ret = _RESMGR_NOREPLY;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_SET_CHROMA:
        if (nbytes == sizeof(tChroma)) {
            tChroma *args = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrSetChroma %d %d %d %d", args->cid, args->mode, args->color0,
                        args->color1);
            setDisplayableChroma(args->cid, args->mode, args->color0, args->color1);
            ret = EOK;
        } else {
            ret = EINVAL;
        }
        break;
    case DCMD_LMGR_SET_REFRESH_RATE:
        if (nbytes == sizeof(tRefreshRate)) {
            tRefreshRate *args = data;
            if (debugOutput)
                hb_info("devCtlHandler: lmgrSetRefreshRate %d %d", args->refresh, args->displayNumber);
            args->success = setDisplayRefresh(args->refresh, args->displayNumber);
            ret = REPLY(tRefreshRate);
        } else {
            ret = EINVAL;
        }
        break;
    default:
        ret = EINVAL;
        break;
    }
    return ret;
}
