#include <atomic.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/procmgr.h>
#include <sys/stat.h>
#include "resmgr.h"

typedef struct {
    unsigned int nfuncs;
    i2c_ocb_t *(*ocb_calloc)(resmgr_context_t *ctp, i2c_dev_t *dev);
    void (*ocb_free)(i2c_ocb_t *ocb);
} ocb_funcs_t;

static volatile unsigned int terminate;

static void sigterm_handler(int signo)
{
    atomic_set(&terminate, 1);
}

int i2c_attach(i2c_dev_t *dev, resmgr_opts_t *opts)
{
    resmgr_connect_funcs_t connect_funcs;
    resmgr_io_funcs_t io_funcs;
    resmgr_attr_t rattr;
    ocb_funcs_t ocb_funcs = { 2, i2c_ocb_calloc, i2c_ocb_free };
    iofunc_mount_t mount = { 0, 0, 0, 0, (iofunc_funcs_t *)&ocb_funcs };
    char devname[_POSIX_PATH_MAX * 4];
    struct sigaction act;

    if (dev == NULL)
        return -1;
    dev->dpp = dispatch_create();
    if (dev->dpp == NULL) {
        perror("dispatch_create() failed");
        return -1;
    }
    if (opts == NULL)
        return -1;
    memset(&rattr, 0, sizeof(rattr));
    rattr.nparts_max = opts->nparts_max;
    rattr.msg_max_size = opts->msg_max;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
    io_funcs.devctl = i2c_devctl;
    io_funcs.unblock = i2c_unblock;
    io_funcs.close_ocb = i2c_close_ocb;
    connect_funcs.unblock = i2c_connect_unblock;
    iofunc_attr_init(&dev->hdr, S_IFCHR | 0666, NULL, NULL);
    dev->hdr.mount = &mount;
    snprintf(devname, sizeof(devname), "/dev/i2c%d", opts->unit);
    dev->id = resmgr_attach(dev->dpp, &rattr, devname, _FTYPE_ANY, 0, &connect_funcs, &io_funcs, dev);
    if (dev->id == -1) {
        perror("resmgr_attach() failed");
        return -1;
    }
    dev->ctp = resmgr_context_alloc(dev->dpp);
    if (dev->ctp == NULL) {
        perror("resmgr_context_alloc() failed");
        return -1;
    }
    sigemptyset(&act.sa_mask);
    sigaddset(&act.sa_mask, SIGTERM);
    act.sa_flags = 0;
    act.sa_handler = sigterm_handler;
    sigaction(SIGTERM, &act, NULL);
    procmgr_daemon(EXIT_SUCCESS, PROCMGR_DAEMON_NOCLOSE | PROCMGR_DAEMON_NODEVNULL);
    while (!terminate) {
        if (dev->ctp == resmgr_block(dev->ctp)) {
            resmgr_handler(dev->ctp);
            continue;
        }
        if (errno != EFAULT)
            atomic_set(&terminate, 1);
    }
    return 0;
}
