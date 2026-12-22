#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include <sys/neutrino.h>
#include <sys/procmgr.h>
#include <sys/stat.h>
#include <sys/trace.h>
#include "device.h"
#include "hblog.h"
#include "sysregs.h"

#define DEVICE_PATH "/dev/sysregs"
#define DMA_AREA_SIZE 0x800
#define MAX_MESSAGE 0x1000
#define STATUS_LINE 30

int main(int argc, char *argv[])
{
    resmgr_attr_t rattr;
    device_attr_t attr;
    resmgr_connect_funcs_t connect;
    resmgr_io_funcs_t io;
    pthread_attr_t thread_attr;
    pthread_t tid;
    dispatch_t *dpp;
    dispatch_context_t *ctp;
    device_t *dev;
    mode_t mode;
    int fd;
    int i;
    int ret;

    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-Main started");
    hb_process_started();
    hb_info("Label: %s QNX: %s Built: %s", hb_get_info("PLABEL"), hb_get_info("QNX_LABEL"), hb_get_info("DATE"));
    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
        hb_error("Can't Get I/O privity >ThreadCtl: %s", strerror(errno));
        exit(1);
    }
    for (i = 0; signals[i] != 0; i++) {
        if (signal(signals[i], signal_handler) == SIG_ERR)
            hb_error("Could not attach signal %d (entry %d) errno %d <%s>", signals[i], i, errno, strerror(errno));
    }
    areas = malloc(sizeof(*areas));
    if (areas == NULL) {
        hb_error("\264Cannot allocate area element");
        exit(1);
    }
    areas->base = 0;
    areas->size = DMA_AREA_SIZE;
    areas->vaddr = 0;
    areas->next = NULL;
    cpu_areas = NULL;
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-Parse options");
    if (parse_options(argc, argv, areas) != 0) {
        hb_error("Error in command line options");
        exit(1);
    }
    if (config_file == NULL) {
        hb_error("No config file specified");
        exit(1);
    }
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-Open parse file");
    fd = open(config_file, O_RDONLY);
    if (fd != -1) {
        TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-Start parse file");
        if (read_config(&fpga_handle, fd, &devices, &num_devices, areas) != 0) {
            hb_error("Error parsing configuration file <%s>", config_file);
            exit(1);
        }
    } else {
        hb_error("Cannot open configuration file <%s> reason <%s>", config_file, strerror(errno));
        exit(1);
    }
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-End parse file");
    if (close(fd) != 0)
        hb_error("Close of configuration file <%s> failed, reason <%s>", config_file, strerror(errno));
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "SYSREGS-Closed parse file");
    status_device_add(&devices, &num_devices);
    if (num_devices == 0) {
        hb_error("No devices available");
        exit(1);
    }
    device_list = calloc(num_devices, sizeof(*device_list));
    i = 0;
    for (dev = devices; dev != NULL; dev = dev->next) {
        device_list[i++] = dev;
        mode = S_IFNAM;
        switch (dev->access) {
        case ACCESS_RO:
            mode |= S_IRUSR | S_IRGRP | S_IROTH;
            break;
        case ACCESS_RMW:
            mode |= S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;
            break;
        case ACCESS_WOC:
            mode |= S_IWUSR | S_IWGRP | S_IWOTH;
            break;
        case ACCESS_WO:
            mode |= S_IWUSR | S_IWGRP | S_IWOTH;
            break;
        }
        dev->attr = malloc(sizeof(device_attr_t));
        if (dev->attr == NULL) {
            hb_error("No mem for attribute");
            exit(1);
        }
        iofunc_attr_init(dev->attr, mode, NULL, NULL);
        ((device_attr_t *)dev->attr)->dev = dev;
    }
    dpp = dispatch_create();
    if (dpp == NULL) {
        hb_error("dispatch_create: %s", strerror(errno));
        exit(1);
    }
    if (verbose > 0)
        hb_error("presetting bits and registers");
    for (i = 0; i < num_devices; i++) {
        dev = device_list[i];
        switch (dev->type) {
        case DEV_PCI:
            if (dev->pci != NULL && dev->pci->vaddr != 0)
                dev->reg = dev->pci->vaddr + dev->offset;
            break;
        case DEV_CPU:
            if (dev->cpu != NULL && dev->cpu->vaddr != 0)
                dev->reg = dev->cpu->vaddr + dev->offset;
            break;
        default:
            hb_error("Unknown device type in structure");
            exit(1);
        }
    }
    device_preset(devices);
    memset(&rattr, 0, sizeof(rattr));
    rattr.msg_max_size = MAX_MESSAGE;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect, _RESMGR_IO_NFUNCS, &io);
    connect.open = io_open;
    io.read = io_read;
    io.write = io_write;
    io.devctl = io_devctl;
    if (verbose > 0)
        hb_error("attaching pathname %s", DEVICE_PATH);
    iofunc_attr_init(&attr.attr, S_IFDIR | S_IRWXU | S_IRWXG | S_IRWXO, NULL, NULL);
    attr.dev = NULL;
    resmgr_id = resmgr_attach(dpp, &rattr, DEVICE_PATH, _FTYPE_ANY, _RESMGR_FLAG_DIR, &connect, &io,
                              (RESMGR_HANDLE_T *)&attr);
    if (resmgr_id == -1) {
        hb_error("resmgr_attach ('%s'): %s", DEVICE_PATH, strerror(errno));
        exit(1);
    }
    if (foreground == 0) {
        if (verbose > 0)
            hb_error("Setting deamon mode");
        if (procmgr_daemon(0, PROCMGR_DAEMON_NOCHDIR | PROCMGR_DAEMON_NOCLOSE | PROCMGR_DAEMON_NODEVNULL) == -1)
            hb_error("procmgr_deamon failed");
    }
    status_size = num_devices * STATUS_LINE;
    status_buffer = malloc(status_size);
    if (status_buffer == NULL) {
        hb_error("malloc status array failed");
        exit(1);
    }
    if (dma_delay != -1) {
        if (pthread_attr_init(&thread_attr) == 0) {
            if (pthread_attr_setdetachstate(&thread_attr, PTHREAD_CREATE_JOINABLE) == 0) {
                ret = pthread_create(&tid, &thread_attr, dma_error_thread, dev);
                if (ret == 0) {
                    if (verbose)
                        hb_error("DMA thread started");
                } else
                    hb_error("dma thread create failed %d <%s>", ret, strerror(ret));
            } else
                hb_error("Setdetachstate for dma thread failed");
        } else
            hb_error("Attribute init for dma thread failed");
    }
    if (verbose > 0)
        hb_error("Starting dispatch loop");
    ctp = dispatch_context_alloc(dpp);
    while (1) {
        ctp = dispatch_block(ctp);
        if (ctp == NULL)
            hb_error("dispatch_block failed: %s", strerror(errno));
        if (dispatch_handler(ctp) != 0) {
            hb_error("dispatch_handler: %s", strerror(errno));
            break;
        }
    }
    if (status_buffer != NULL) {
        free(status_buffer);
        status_buffer = NULL;
    }
    if (resmgr_id != -1 && resmgr_detach(dpp, resmgr_id, 0) != 0)
        hb_error("resmgr_detach: %s", strerror(errno));
    hb_process_terminated();
    return 0;
}
