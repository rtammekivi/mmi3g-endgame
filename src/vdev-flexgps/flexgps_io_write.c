#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "flexgps.h"
#include "flexgps_resmgr.h"

int flexgps_io_write(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb)
{
    int status;
    char *buf;

    if ((status = iofunc_write_verify(ctp, msg, ocb, NULL)) != EOK)
        return status;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    _IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
    buf = malloc(msg->i.nbytes + 1);
    if (buf == NULL)
        return ENOMEM;
    if (resmgr_msgread(ctp, buf, msg->i.nbytes, sizeof(msg->i)) == -1) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s error on resmgr_msgread: errno = %d -> %s\n", __progname, errno,
                  strerror(errno));
        free(buf);
        return -1;
    }
    buf[msg->i.nbytes] = '\0';
    printf("Received %d bytes = '%s'\n", msg->i.nbytes, buf);
    free(buf);
    if (msg->i.nbytes > 0)
        ocb->attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
    return EOK;
}
