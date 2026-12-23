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

starter_ocb *starterOcbCalloc(resmgr_context_t *ctp, iofunc_attr_t *attr);
void starterOcbFree(iofunc_ocb_t *ocb);

struct resmgr *resmgr;
static resmgr_connect_funcs_t starterConnectFuncs;
static resmgr_io_funcs_t starterIoFuncs;
static resmgr_connect_funcs_t statusConnectFuncs;
static resmgr_io_funcs_t statusIoFuncs;
static resmgr_connect_funcs_t packageConnectFuncs;
static resmgr_io_funcs_t packageIoFuncs;
static iofunc_funcs_t starterOcbFuncs;
static iofunc_mount_t starterMount = { 0, 0, 0, 0, &starterOcbFuncs };
static iofunc_funcs_t starterOcbFuncs = { _IOFUNC_NFUNCS,
                                          (iofunc_ocb_t *(*)(resmgr_context_t *, iofunc_attr_t *))starterOcbCalloc,
                                          starterOcbFree };

int io_read_starter(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb);
int io_write_starter(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb);
int io_devctl_starter(resmgr_context_t *ctp, io_devctl_t *msg, iofunc_ocb_t *ocb)
    __asm__("FUN_08043c74");
int io_unblock_starter(resmgr_context_t *ctp, io_pulse_t *msg, iofunc_ocb_t *ocb);
int io_read_status(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *pOcb);
int io_write_package(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *pOcb);
int io_read_package(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *pOcb);
int resmgr_interfaceAvailPulse(message_context_t *ctp, int code, unsigned flags, void *handle);
int resmgr_packageChangedPulse(message_context_t *ctp, int code, unsigned flags, void *handle);

void resmgr_init(struct starter_info *info)
{
    resmgr_attr_t rattr;
    char path[256];
    struct resmgr *res;
    unsigned configId;
    unsigned i;

    if (info == NULL) {
        exit(EXIT_FAILURE);
    }
    {
        struct resmgr *p = &info->resmgr;
        resmgr = p;
        res = p;
        p->coid = -1;
        p->ifAvailCode = -1;
        p->pkgChangedCode = -1;
        p->pathspaceCode = -1;
        p->deathCode = -1;
        p->ctp = NULL;
    }
    configId = sconfig_configId();
    res->version.major = 1;
    res->version.minor = 2;
    res->version.configMajor = configId >> 16;
    res->version.configMinor = configId & 0xffff;
    if ((res->dpp = dispatch_create()) == NULL) {
        utils_error(_SLOG_CRITICAL, "resmgr couldn't dispatch_create: %s", strerror(errno));
        exit(EXIT_FAILURE);
    }
    memset(&rattr, 0, sizeof(rattr));
    rattr.nparts_max = 1;
    rattr.msg_max_size = 2048;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &starterConnectFuncs, _RESMGR_IO_NFUNCS, &starterIoFuncs);
    starterIoFuncs.read = io_read_starter;
    starterIoFuncs.write = io_write_starter;
    starterIoFuncs.devctl = io_devctl_starter;
    starterIoFuncs.unblock = io_unblock_starter;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &statusConnectFuncs, _RESMGR_IO_NFUNCS, &statusIoFuncs);
    statusIoFuncs.read = io_read_status;
    iofunc_attr_init(&info->attr, S_IFCHR | 0666, NULL, NULL);
    info->attr.mount = &starterMount;
    if (resmgr_attach(res->dpp, &rattr, "/dev/starter/start", _FTYPE_ANY, 0, &starterConnectFuncs, &starterIoFuncs,
                      &info->attr) == -1) {
        utils_error(_SLOG_CRITICAL, "resmgr couldn't attach pathname %s: Reason %s", "/dev/starter/start",
                    strerror(errno));
        exit(EXIT_FAILURE);
    }
    if (resmgr_attach(res->dpp, &rattr, "/dev/starter/status", _FTYPE_ANY, 0, &statusConnectFuncs, &statusIoFuncs,
                      &info->attr) == -1) {
        utils_error(_SLOG_CRITICAL, "resmgr couldn't attach pathname %s: Reason %s", "/dev/starter/status",
                    strerror(errno));
        exit(EXIT_FAILURE);
    }
    if (config.debug) {
        iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &packageConnectFuncs, _RESMGR_IO_NFUNCS, &packageIoFuncs);
        packageIoFuncs.write = io_write_package;
        packageIoFuncs.read = io_read_package;
        for (i = 0; i < info->sconfig.packages.count; i++) {
            package_attr *attr = malloc(sizeof(package_attr));

            if (attr == NULL) {
                utils_error(_SLOG_ERROR, "malloc() failed in 'sdebug' ERRNO: '%s'", strerror(errno));
                exit(EXIT_FAILURE);
            }
            iofunc_attr_init(&attr->attr, S_IFCHR | 0666, NULL, NULL);
            attr->package = &info->sconfig.packages.tab[i];
            attr->number = i;
            attr->info = info;
            sprintf(path, "%s/%s", "/dev/starter/packages", attr->package->name);
            resmgr_attach(res->dpp, &rattr, path, _FTYPE_ANY, 0, &packageConnectFuncs, &packageIoFuncs, &attr->attr);
        }
    }
    res->coid = message_connect(res->dpp, MSG_FLAG_SIDE_CHANNEL);
    res->ifAvailCode = pulse_attach(res->dpp, MSG_FLAG_ALLOC_PULSE, 0, resmgr_interfaceAvailPulse, info);
    res->pkgChangedCode = pulse_attach(res->dpp, MSG_FLAG_ALLOC_PULSE, 0, resmgr_packageChangedPulse, info);
    res->pathspaceCode = pulse_attach(res->dpp, MSG_FLAG_ALLOC_PULSE, 0, startmgr_pathspacePulse, info);
    res->deathCode = pulse_attach(res->dpp, MSG_FLAG_ALLOC_PULSE, 0, startmgr_daemonDeathPulse, info);
    SIGEV_PULSE_INIT(&res->pathspaceEvent, res->coid, SIGEV_PULSE_PRIO_INHERIT, res->pathspaceCode, 0);
    SIGEV_PULSE_INIT(&res->deathEvent, res->coid, SIGEV_PULSE_PRIO_INHERIT, res->deathCode, 0);
    if (res->ifAvailCode == -1 || res->pkgChangedCode == -1 || res->pathspaceCode == -1 || res->deathCode == -1) {
        utils_error(_SLOG_CRITICAL, "resmgr couldn't attach pulses for pathname %s: Reason %s", "/dev/starter/status",
                    strerror(errno));
        exit(EXIT_FAILURE);
    }
}

void resmgr_interfaceAvail(void)
{
    MsgSendPulse(resmgr->coid, -1, resmgr->ifAvailCode, 0);
}

void resmgr_packageChanged(int package)
{
    resmgr->changedPackage = package;
    MsgSendPulse(resmgr->coid, -1, resmgr->pkgChangedCode, 0);
}

void resmgr_start(struct starter_info *info)
{
    struct resmgr *disp;

    if (info != NULL) {
        disp = &info->resmgr;
        disp->ctp = dispatch_context_alloc(disp->dpp);
        while (startmgr_running()) {
            if ((disp->ctp = dispatch_block(disp->ctp)) != NULL) {
                dispatch_handler(disp->ctp);
            } else {
                utils_error(_SLOG_ERROR, "resmgr dispatch_block failed: %s", strerror(errno));
            }
        }
    }
}

int io_read_starter(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb)
{
    int status = ENOSYS;

    if (ctp != NULL && msg != NULL && ocb != NULL) {
        struct starter_info *info = (struct starter_info *)ocb->attr;
        starter_ocb *pOcb = (starter_ocb *)ocb;
        int nbytes = info->sconfig.interfaces.count;

        status = iofunc_read_verify(ctp, msg, ocb, NULL);
        if (config.verbose > 5) {
            utils_debug("io_read_starter iofunc_read_verify status %d pOcb %p", status, pOcb);
        }
        if (status == EOK && (msg->i.xtype & _IO_XTYPE_MASK) == _IO_XTYPE_NONE && msg->i.nbytes >= (int)nbytes) {
            if (startmgr_updateInterfaces(pOcb->interfaceStates)) {
                MsgReply(ctp->rcvid, nbytes, pOcb->interfaceStates, nbytes);
                pOcb->hdr.attr->flags |= IOFUNC_ATTR_ATIME;
            } else {
                pOcb->rcvid = ctp->rcvid;
                pOcb->state = 2;
            }
            status = _RESMGR_NOREPLY;
        }
        if (status != _RESMGR_NOREPLY) {
            if (config.verbose > 4) {
                utils_debug("io_read_starter send error reply for pOcb %p", pOcb);
            }
            MsgError(ctp->rcvid, ENOSYS);
        }
    }
    return status;
}

int io_write_starter(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb)
{
    int status = ENOSYS;

    if (ctp != NULL && msg != NULL && ocb != NULL) {

        status = iofunc_write_verify(ctp, msg, ocb, NULL);
        if (status == EOK) {
            if ((msg->i.xtype & _IO_XTYPE_MASK) == _IO_XTYPE_NONE) {
                unsigned nbytes = msg->i.nbytes;
                int *buf = (nbytes) ? alloca(nbytes) : NULL;

                if (buf != NULL) {
                    if (config.verbose > 5) {
                        utils_debug("io_write_starter msg size = %u", nbytes);
                    }
                    resmgr_msgread(ctp, buf, nbytes, sizeof(msg->i));
                    if (nbytes >= 8) {
                        if (config.verbose > 5) {
                            utils_debug("io_write_starter status = %d", status);
                        }
                        if (status == EOK) {
                            if (startmgr_requestPackages(buf[0], &buf[1], (nbytes - 4) / 4) != 0) {
                                status = ENOSYS;
                            }
                        }
                    }
                } else {
                    status = ENOSYS;
                }

                _IO_SET_WRITE_NBYTES(ctp, msg->i.nbytes);
                if (msg->i.nbytes > 0) {
                    ocb->attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;
                }
            } else {
                status = ENOSYS;
            }
        }
    }
    return status;
}
