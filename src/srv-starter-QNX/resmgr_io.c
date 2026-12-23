#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <devctl.h>
#include <sys/neutrino.h>
#include <sys/iofunc.h>
#include <sys/resmgr.h>
#include <sys/dispatch.h>
#include <sys/slog.h>
#include <sys/stat.h>
#include "srv-starter.h"

#define STATUS_SIZE 0x10000

extern struct resmgr *resmgr __asm__("d_0804e438");
extern const char formatString[] __asm__("s_0804a494");

int io_unblock_starter(resmgr_context_t *ctp, io_pulse_t *msg, iofunc_ocb_t *ocb)
{
    starter_ocb *pOcb = (starter_ocb *)ocb;
    int status = ENOSYS;

    if (config.verbose > 5) {
        utils_debug("io_unblock_starter pOcb %p", pOcb);
    }
    if (ctp != NULL && msg != NULL && pOcb != NULL) {
        status = iofunc_unblock_default(ctp, msg, &pOcb->hdr);
        if (status == _RESMGR_DEFAULT) {
            pOcb->state = 1;
            status = ETIMEDOUT;
        }
    }
    return status;
}

starter_ocb *starterOcbCalloc(resmgr_context_t *ctp, iofunc_attr_t *attr)
{
    package_tab *ptab = sconfig_packageTab();
    struct starter_info *info;
    struct resmgr *res;
    starter_ocb *pOcb = NULL;
    unsigned char count;

    if (ctp == NULL || attr == NULL) {
        return NULL;
    }
    info = (struct starter_info *)attr;
    res = &info->resmgr;
    count = info->sconfig.interfaceCount;
    pOcb = calloc(1, sizeof(starter_ocb) + 2 * count);
    if (pOcb == NULL) {
        utils_error(_SLOG_ERROR, "calloc() failed in starterOcbCalloc! ERRNO: '%s'", strerror(errno));
        return NULL;
    }
    pOcb->interfaceStates = malloc(count);
    if (pOcb->interfaceStates == NULL) {
        utils_error(_SLOG_ERROR, "malloc() failed in 'pStarterOcb->comittedInterfaceState' ERRNO: '%s'",
                    strerror(errno));
        free(pOcb);
        return NULL;
    }
    pOcb->waitingInterfaces = malloc(count);
    if (pOcb->waitingInterfaces == NULL) {
        utils_error(_SLOG_ERROR, "malloc() failed in 'pStarterOcb->waitingInterfaces' ERRNO: '%s'", strerror(errno));
        free(pOcb);
        return NULL;
    }
    pOcb->prev = &info->resmgr.ocbs;
    pOcb->next = res->ocbs;
    if (pOcb->next != NULL) {
        res->ocbs->prev = &pOcb->next;
    }
    res->ocbs = pOcb;
    pOcb->packageRunning = malloc(ptab->count * sizeof(int));
    if (pOcb->packageRunning == NULL) {
        utils_error(_SLOG_ERROR, "malloc() failed in 'pStarterOcb->comittedPackageState' ERRNO: '%s'", strerror(errno));
        return NULL;
    }
    pOcb->package = malloc(ptab->count * sizeof(int));
    if (pOcb->package == NULL) {
        utils_error(_SLOG_ERROR, "malloc() failed in 'pStarterOcb->waitingPackage' ERRNO: '%s'", strerror(errno));
        return NULL;
    }
    memset(pOcb->packageRunning, 0xff, ptab->count);
    memset(pOcb->interfaceStates, 0xff, info->sconfig.interfaceCount);
    pOcb->state = 1;
    if (config.verbose > 5) {
        utils_debug("starterOcbCalloc Pid = %d, pOcb = %p", ctp->info.pid, pOcb);
    }
    return pOcb;
}

void starterOcbFree(iofunc_ocb_t *ocb)
{
    if (ocb != NULL) {
        starter_ocb *pOcb = (starter_ocb *)ocb;
        *pOcb->prev = pOcb->next;
        if (*pOcb->prev) {
            pOcb->next->prev = pOcb->prev;
        }
        if (config.verbose > 5) {
            utils_debug("starterOcbFree pOcb %p", pOcb);
        }
        free(pOcb);
    }
}

int io_read_status(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
    int status = ENOSYS;

    if (ctp != NULL && msg != NULL && ocb != NULL) {
        iofunc_ocb_t *pOcb = ocb;
        struct resmgr *res = &((struct starter_info *)pOcb->attr)->resmgr;
        char *start;
        unsigned len;
        unsigned nbytes;

        status = iofunc_read_verify(ctp, msg, ocb, NULL);
        if (status != EOK) {
            return status;
        }
        if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
            return ENOSYS;
        }
        if (res->statusMsg == NULL) {
            res->statusMsg = malloc(STATUS_SIZE);
            if (res->statusMsg == NULL) {
                utils_error(_SLOG_ERROR, "malloc() failed in 'resmgr_info->status_msg' ERRNO: '%s'", strerror(errno));
                exit(EXIT_FAILURE);
            }
            status_create(res->statusMsg, -1);
            pOcb->offset = 0;
        }
        start = res->statusMsg + pOcb->offset;
        len = strlen(start);
        nbytes = msg->i.nbytes;
        if (nbytes > len) {
            nbytes = len;
        }
        MsgReply(ctp->rcvid, nbytes, start, nbytes);
        pOcb->offset += nbytes;
        if (nbytes != 0) {
            pOcb->attr->flags |= IOFUNC_ATTR_ATIME;
        } else {
            free(res->statusMsg);
            res->statusMsg = NULL;
            pOcb->offset = 0;
        }
    }
    return status;
}

int io_write_package(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *pOcb)
{
    char buf[20];
    int status;
    int nbytes;
    int command = 3;

    if (ctp != NULL && msg != NULL && pOcb != NULL) {
        package_attr *attr = (package_attr *)pOcb->attr;
        struct starter_info *info = attr->info;

        nbytes = msg->i.nbytes;
        status = iofunc_write_verify(ctp, msg, pOcb, NULL);
        if (status != EOK) {
            return status;
        }
        if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
            return ENOSYS;
        }
        _IO_SET_WRITE_NBYTES(ctp, nbytes);
        if (nbytes >= (int)sizeof(buf)) {
            nbytes = sizeof(buf) - 1;
        }
        resmgr_msgread(ctp, buf, nbytes, sizeof(msg->i));
        buf[nbytes] = '\0';
        if (strncmp("start", buf, 5) == 0) {
            if (config.verbose > 3) {
                utils_debug("Debug START package #%d (%s)", attr->number, attr->package->name);
            }
            command = 2;
        } else if (strncmp("stop", buf, 4) == 0) {
            if (config.verbose > 3) {
                utils_debug("Debug STOP package #%d (%s)", attr->number, attr->package->name);
            }
            command = 3;
        } else {
            if (config.verbose > 3) {
                utils_debug("Invalid debug command on package #%d (%s)", attr->number, attr->package->name);
            }
            return EINVAL;
        }
        if (startmgr_requestPackages(command, &attr->number, 1) == 0) {
            if (nbytes > 0) {
                info->attr.flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
            }
            return EOK;
        }
        return ENOSYS;
    }
    return ENOSYS;
}

int io_read_package(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
    int status = ENOSYS;

    if (ctp != NULL && msg != NULL && ocb != NULL) {
        iofunc_ocb_t *pOcb = ocb;
        package_attr *attr = (package_attr *)pOcb->attr;
        struct resmgr *res = &attr->info->resmgr;
        char *start;
        unsigned len;
        unsigned nbytes;

        status = iofunc_read_verify(ctp, msg, ocb, NULL);
        if (status != EOK) {
            return status;
        }
        if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE) {
            return ENOSYS;
        }
        if (res->statusMsg == NULL) {
            res->statusMsg = malloc(STATUS_SIZE);
            if (res->statusMsg == NULL) {
                utils_error(_SLOG_ERROR, "malloc() failed in 'resmgr_info->status_msg' ERRNO: '%s'", strerror(errno));
                exit(EXIT_FAILURE);
            }
            status_create(res->statusMsg, attr->number);
            pOcb->offset = 0;
        }
        start = res->statusMsg + pOcb->offset;
        len = strlen(start);
        nbytes = msg->i.nbytes;
        if (nbytes > len) {
            nbytes = len;
        }
        MsgReply(ctp->rcvid, nbytes, start, nbytes);
        pOcb->offset += nbytes;
        if (nbytes != 0) {
            pOcb->attr->flags |= IOFUNC_ATTR_ATIME;
        } else {
            free(res->statusMsg);
            res->statusMsg = NULL;
            pOcb->offset = 0;
        }
    }
    return status;
}

int resmgr_interfaceAvailPulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    if (ctp != NULL && handle != NULL) {
        struct starter_info *info = handle;
        struct resmgr *res = &info->resmgr;
        int nbytes = info->sconfig.interfaces.count;
        starter_ocb *pOcb = res->ocbs;

        if (config.verbose > 4) {
            utils_debug(formatString, "resmgr received interfaceAvail notification");
        }
        startmgr_retrigger(-2);
        while (pOcb != NULL) {
            if (pOcb->state == 2) {
                if (startmgr_updateInterfaces(pOcb->interfaceStates)) {
                    MsgReply(pOcb->rcvid, nbytes, pOcb->interfaceStates, nbytes);
                    pOcb->hdr.attr->flags |= IOFUNC_ATTR_ATIME;
                    pOcb->state = 1;
                    if (config.verbose > 5) {
                        utils_debug("resmgr read reply to rcvid = %d, pOcb %p", pOcb->rcvid, pOcb);
                    }
                }
            } else if (pOcb->state == 7) {
                if (startmgr_interfacesAvail(pOcb->waitingInterfaces)) {
                    struct {
                        io_devctl_t hdr;
                        int data;
                    } reply;

                    memset(&reply, 0, sizeof(reply));
                    MsgReply(pOcb->rcvid, EOK, &reply, sizeof(reply));
                    pOcb->state = 1;
                    if (config.verbose > 5) {
                        utils_debug("resmgr devctl reply to rcvid = %d, pOcb %p", pOcb->rcvid, pOcb);
                    }
                }
            }
            pOcb = pOcb->next;
        }
    }
    return 0;
}

int resmgr_packageChangedPulse(message_context_t *ctp, int code, unsigned flags, void *handle)
{
    struct {
        io_devctl_t hdr;
        union {
            package_info info;
            package_request req;
            int changed;
        } data;
        int end;
    } reply;

    if (ctp != NULL && handle != NULL) {
        struct starter_info *info = handle;
        struct resmgr *res = &info->resmgr;
        struct sconfig *cfg = &info->sconfig;
        starter_ocb *pOcb = res->ocbs;

        if (config.verbose > 4) {
            utils_debug(formatString, "resmgr received packageChanged notification");
        }
        startmgr_retrigger(-5);
        while (pOcb != NULL) {
            if (pOcb->state == 6) {
                if (config.verbose > 5) {
                    utils_debug("USAGE_START_DEVCTL_WAIT_PKG_STATE checks for changed packages", pOcb->rcvid, pOcb);
                }
                if (startmgr_updatePackage(pOcb, 0)) {
                    package_t *package;

                    if (config.verbose > 5) {
                        utils_debug("USAGE_START_DEVCTL_WAIT_PKG_STATE found changed packages", pOcb->rcvid, pOcb);
                    }
                    package = &cfg->packages.tab[pOcb->package[0]];
                    reply.data.info.requested = package->request;
                    reply.data.info.state = package->state;
                    reply.data.info.entryAction = package->entry.action;
                    reply.data.info.exitAction = package->exit.action;
                    strcpy(reply.data.info.entryArg, package->entry.param);
                    strcpy(reply.data.info.exitArg, package->exit.param);
                    strcpy(reply.data.info.name, package->name);
                    reply.end = 0;
                    reply.hdr.o.ret_val = 0;
                    reply.hdr.o.nbytes = 2372;
                    MsgReply(pOcb->rcvid, EOK, &reply, 2372);
                    pOcb->state = 1;
                }
            } else if (pOcb->state == 8) {
                package_tab *ptab = sconfig_packageTab();
                int changed;
                unsigned i;

                if (config.verbose > 5) {
                    utils_debug(formatString, "USAGE_START_DEVCTL_WAIT_ALL_PKG_STATE checks for changed packages");
                }
                changed = 0;
                for (i = 0; i < ptab->count && !changed; i++) {
                    changed = startmgr_updatePackage(pOcb, i);
                }
                if (changed) {
                    struct {
                        io_devctl_t hdr;
                        int package;
                    } *all = (void *)&reply;

                    memset(all, 0, sizeof(all->hdr));
                    all->package = info->resmgr.changedPackage;
                    MsgReply(pOcb->rcvid, EOK, all, sizeof(*all));
                    pOcb->state = 1;
                }
            }
            pOcb = pOcb->next;
        }
    }
    return 0;
}
