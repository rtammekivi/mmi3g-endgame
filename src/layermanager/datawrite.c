#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include <unistd.h>

#include "hblog.h"
#include "layermanager.h"
#include "resmgr.h"

int dataWriteHandler(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb)
{
    int id = 0;
    char *rest = NULL;
    int status;
    char *buffer;
    char *token;

    if ((status = iofunc_write_verify(ctp, msg, ocb, NULL)) != EOK)
        return status;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    _IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
    buffer = calloc(1, msg->i.nbytes + 1);
    if (buffer == NULL)
        return ENOMEM;
    if (resmgr_msgread(ctp, buffer, msg->i.nbytes, sizeof(msg->i)) == -1) {
        free(buffer);
        return errno;
    }
    buffer[msg->i.nbytes] = '\0';
    token = nextToken(buffer, &rest);
    if (token != NULL) {
        if (strcmp("s-shot", token) == 0) {
            if (rest != NULL) {
                token = nextToken(buffer, &rest);
                if (token != NULL) {
                    id = strtol(token, NULL, 0);
                    if (rest != NULL) {
                        token = nextToken(buffer, &rest);
                        if (token != NULL) {
                            snapshotDisplay(id, token);
                            goto done;
                        }
                    }
                }
            }
        } else if (strcmp("d-shot", token) == 0) {
            if (rest != NULL) {
                token = nextToken(buffer, &rest);
                if (token != NULL) {
                    id = strtol(token, NULL, 0);
                    if (rest != NULL) {
                        token = nextToken(buffer, &rest);
                        if (token != NULL) {
                            snapshotDisplayable(id, token);
                            goto done;
                        }
                    }
                }
            }
        } else if (strcmp("da-shot", token) == 0) {
            if (rest != NULL) {
                token = nextToken(buffer, &rest);
                if (token != NULL) {
                    id = strtol(token, NULL, 0);
                    if (rest != NULL) {
                        token = nextToken(buffer, &rest);
                        if (token != NULL) {
                            snapshotAlpha(id, token);
                            goto done;
                        }
                    }
                }
            }
        }
    }
    hb_error("dataWriteHandler: Invalid arguments: '%s'", buffer);
done:
    free(buffer);
    if (msg->i.nbytes > 0)
        ocb->attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
    return _RESMGR_NPARTS(0);
}

