#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <pthread.h>
#include <sys/slog.h>
#include <sys/procmgr.h>
#include "hblog.h"
#include "vdev-medialaunch.h"

int signals[] = { SIGTERM, SIGINT, SIGHUP, SIGALRM, SIGQUIT, SIGABRT, 0 };

void signal_handler(int sig)
{
    int ret;

    hb_slogf(HB_SLOG_CODE(8), _SLOG_INFO, "Got Signal (%d)", sig);
    cleanup();
    if ((ret = pthread_mutex_destroy(&massctrl_mutex)) != 0)
        ml_log(0x8000, 1, 2, "%s: mutex destory failed %d <%s>", progname, ret, strerror(ret));
    if ((ret = pthread_mutex_destroy(&dev_attr_mutex)) != 0)
        ml_log(0x8000, 1, 2, "%s: mutex destory failed %d <%s>", progname, ret, strerror(ret));
    if (progname != NULL) {
        free(progname);
        progname = NULL;
    }
    hb_process_terminated();
    exit(0);
}

int main(int argc, char *argv[])
{
    resmgr_attr_t rattr;
    dispatch_t *dpp;
    dispatch_context_t *ctp;
    int id;
    int i;
    struct sigevent event;

    hb_process_started();
    hb_info("Label: %s QNX: %s Built: %s", hb_get_info("PLABEL"), hb_get_info("QNX_LABEL"), hb_get_info("DATE"));
    for (i = 0; signals[i] != 0; i++) {
        if (signal(signals[i], signal_handler) == SIG_ERR)
            hb_error("%s: Could not attach signal %d (entry %d) errno %d <%s>", progname, signals[i], i, errno,
                     strerror(errno));
    }
    ml_attr.ctrl.argc = argc;
    ml_attr.ctrl.argv = argv;
    init_globals();
    parse_options();
    read_config();
    if (check_prerequisites() == -1) {
        ml_log(0x8000, 1, 1, "%s: pre-requisites failure!\n", progname);
        return 1;
    }
    if ((dpp = dispatch_create()) == NULL) {
        hb_error("%s: dispatch_create: %s", progname, strerror(errno));
        return 1;
    }
    memset(&rattr, 0, sizeof(rattr));
    rattr.nparts_max = 1;
    rattr.msg_max_size = 2048;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
    io_funcs.read = io_read;
    io_funcs.write = io_write;
    io_funcs.notify = io_notify;
    io_funcs.close_ocb = io_close_ocb;
    connect_funcs.open = io_open;
    io_funcs.devctl = io_devctl;
    iofunc_attr_init(&ml_attr.attr, S_IFNAM | 0666, NULL, NULL);
    ml_attr.attr.mount = &ml_mount;
    ml_attr.notify[0].cnt = ml_attr.notify[1].cnt = ml_attr.notify[2].cnt = 0x7fffffff;
    ml_attr.notify[0].list = ml_attr.notify[1].list = ml_attr.notify[2].list = NULL;
    if ((id = resmgr_attach(dpp, &rattr, "/dev/medialauncher", _FTYPE_ANY, 0, &connect_funcs, &io_funcs,
                            &ml_attr.attr)) == -1) {
        ml_log(0x8000, 1, 0, "%s: Unable to create device entry!", progname);
        return 1;
    }
    if (procmgr_daemon(0, PROCMGR_DAEMON_NOCLOSE | PROCMGR_DAEMON_NODEVNULL) == -1) {
        ml_log(0x8000, 1, 0, "%s: procmgr_daemon() failure! <%s>", progname, strerror(errno));
        return 1;
    }
    ml_log(0x8000, 1, 4, "%s: daemon mode set!", progname);
    if (ml_instance_running() != 0)
        exit(1);
    if ((ml_attr.ctrl.chid = message_connect(dpp, MSG_FLAG_SIDE_CHANNEL)) == -1) {
        ml_log(0x8000, 1, 0, "%s: Unable to attach to channel!", progname);
        return 1;
    }
    if (pulse_attach(dpp, 0, 0, pulse_handler, NULL) == -1) {
        ml_log(0x8000, 1, 0, "%s: Unable to attach pulse handler!", progname);
        return 1;
    }
    SIGEV_PULSE_INIT(&event, ml_attr.ctrl.chid, -1, 0, 0);
    if (procmgr_event_notify(PROCMGR_EVENT_PATHSPACE, &event) == -1) {
        ml_log(0x8000, 1, 0, "%s: procmgr_event_notify( register ) failed!", progname);
        return 1;
    }
    ctp = dispatch_context_alloc(dpp);
    while (!terminate) {
        if ((ctp = dispatch_block(ctp)) == NULL) {
            ml_log(0x8000, 1, 0, "%s: dispatch_block() failed!", progname);
            return 1;
        }
        if (dispatch_handler(ctp) != 0) {
            hb_error("%s: dispatch_handler(): %s", progname, strerror(errno));
            break;
        }
    }
    return 1;
}
