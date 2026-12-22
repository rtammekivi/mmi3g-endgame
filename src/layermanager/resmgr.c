#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include <unistd.h>

#include "hblog.h"
#include "layermanager.h"
#include "resmgr.h"

void replyPending(int cid)
{
    if (intMapContains(pendingReplies, cid)) {
        int rcvid = intMapGet(pendingReplies, cid);
        if (rcvid != -1) {
            MsgReply(rcvid, 0, 0, 0);
            intMapSet(pendingReplies, cid, -1);
        }
    }
}

void terminate(int status)
{
    hb_process_terminated();
    exit(status);
}

void signalHandler(int signal)
{
    hb_slogf(HB_SLOG_CODE(8), 5, "Got Signal (%d)", signal);
    terminate(0);
}

int dataReadHandler(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
    int status;
    int left;
    int nbytes;
    int nparts;

    if ((status = iofunc_read_verify(ctp, msg, ocb, NULL)) != EOK)
        return status;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    dumpAll(statusText, sizeof(statusText));
    ocb->attr->nbytes = strlen(statusText);
    left = ocb->attr->nbytes - ocb->offset;
    nbytes = min(msg->i.nbytes, left);
    if (nbytes > 0) {
        SETIOV(ctp->iov, statusText + ocb->offset, nbytes);
        _IO_SET_READ_NBYTES(ctp, nbytes);
        ocb->offset += nbytes;
        nparts = 1;
    } else {
        _IO_SET_READ_NBYTES(ctp, 0);
        nparts = 0;
    }
    if (msg->i.nbytes > 0)
        ocb->attr->flags |= IOFUNC_ATTR_ATIME;
    return _RESMGR_NPARTS(nparts);
}

char *nextToken(char *text, char **rest)
{
    char *start;

    if (text == NULL)
        return NULL;
    if (rest == NULL)
        return NULL;
    if (*rest != NULL)
        text = *rest;
    while (*text == ' ')
        text++;
    if (*text == '\0') {
        *rest = NULL;
        return NULL;
    }
    start = text;
    while (*text != ' ' && *text != '\n' && *text != '\0')
        text++;
    if (*text == ' ') {
        *text = '\0';
        *rest = text + 1;
    } else {
        if (*text == '\n')
            *text = '\0';
        *rest = NULL;
    }
    return start;
}
