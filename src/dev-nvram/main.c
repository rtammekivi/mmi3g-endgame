#include <atomic.h>
#include <errno.h>
#include <fcntl.h>
#include <libgen.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <hw/pci.h>
#include <sys/dispatch.h>
#include <sys/mman.h>
#include <sys/neutrino.h>
#include <sys/stat.h>
#include <sys/trace.h>
#include "dev-nvram.h"

#define EXIT(status)                                                                                                 \
    do {                                                                                                             \
        TRACE_ERROR("exit(%d)", status);                                                                             \
        terminate(status);                                                                                           \
    } while (0)

enum { AREA_NAME, AREA_SIZE, AREA_GLOBAL };

extern char *__progname;

static inline volatile uint32_t *map_signal_reg(void)
{
    struct pci_dev_info info;
    volatile uint32_t *reg;

    if (pci_attach(0) == -1) {
        TRACE_ERROR("could not attach to PCI server");
        return NULL;
    }
    memset(&info, 0, sizeof(info));
    info.VendorId = config.vid;
    info.DeviceId = config.did;
    if (pci_attach_device(NULL, 0xfd0021, 0, &info) == NULL) {
        TRACE_ERROR("could not locate PCI device %04x:%04x", config.vid, config.did);
        return NULL;
    }
    reg = mmap_device_memory(NULL, 4, PROT_READ | PROT_WRITE | PROT_NOCACHE, 0,
                             info.CpuBaseAddress[config.bar] + config.offset);
    if (reg == MAP_FAILED) {
        TRACE_ERROR("could not map signalling register");
        return NULL;
    }
    return reg;
}

static inline int check_guard(int *status)
{
    int fd;
    unsigned char *p;
    uint64_t i;

    fd = shm_open("/dev/nvram/.guard", O_RDWR, 0777);
    if (fd == -1)
        return -1;
    p = mmap(0, guard_size, PROT_READ | PROT_WRITE | PROT_NOCACHE, MAP_SHARED, fd, 0);
    if (p == MAP_FAILED)
        return -1;
    *status = 1;
    for (i = 0; i < guard_size; i++) {
        if (*p != i % 256)
            *status = 0;
        *p++ = 0;
    }
    TRACE_ERROR("SelfRefresh was %s", *status ? "probably active" : "inactive");
    return munmap(p, guard_size);
}

int main(int argc, char **argv)
{
    resmgr_connect_funcs_t connect_funcs;
    resmgr_io_funcs_t io_funcs;
    iofunc_attr_t attr;
    resmgr_attr_t resmgr_attr;
    char path[80];
    char version[256];
    int i = 0;
    int ret;
    char *options;
    char *value = NULL;
    char *name;
    uint64_t size;
    int global;
    dispatch_t *dpp;
    dispatch_context_t *ctp;

    progname = basename(__progname);
    guard_size = sysconf(_SC_PAGESIZE);
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "NVRAM-Main started");
    if (argv == NULL) {
        TRACE_ERROR("argv is NULL");
        return 1;
    }
    while ((i = getopt(argc, argv, "A:B:D:dm:V:v")) != -1) {
        switch (i) {
        case 'd':
            config.severity = 8;
            break;
        case 'v':
            config.verbose++;
            break;
        case 'V':
            config.vid = strtoul(optarg, NULL, 0);
            break;
        case 'D':
            config.did = strtoul(optarg, NULL, 0);
            break;
        case 'B':
            config.bar = strtoul(optarg, NULL, 0);
            break;
        case 'A':
            config.offset = strtoul(optarg, NULL, 0);
            break;
        case 'm':
            config.mask = strtoul(optarg, NULL, 0);
            break;
        default:
            TRACE_ERROR("unknown option (%c) detected", i);
            EXIT(1);
            break;
        }
    }
    TRACE_NOTICE("%s", version_string(version, sizeof(version)));
    TRACE_NOTICE("page_size:%ld", guard_size);
    if (config.vid != -1 || config.did != -1 || config.bar != -1 || config.offset != -1 || config.mask != 0) {
        if (config.vid == -1 || config.did == -1 || config.bar == -1 || config.offset == -1 || config.mask == 0) {
            TRACE_ERROR("Not all option for specifying FPGA access given");
            EXIT(1);
        }
    }
    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) {
        TRACE_ERROR("Can't Get I/O privity >ThreadCtl: %s", strerror(errno));
        EXIT(1);
    }
    if (config.vid != -1) {
        TRACE_NOTICE("signalling register %04x:%04x:%d:%x:%x [vid:did:bar:offs:mask]", config.vid, config.did,
                     config.bar, config.offset, config.mask);
        if ((signal_reg = map_signal_reg()) == NULL) {
            TRACE_ERROR("cannot map signalling register");
            EXIT(1);
        }
        atomic_clr(signal_reg, config.mask);
    } else {
        TRACE_NOTICE("no signalling register used");
    }
    for (i = 0; signals[i] != 0; i++) {
        if (signal(signals[i], signal_handler) == SIG_ERR) {
            TRACE_ERROR("Could not attach signal %d (entry %d) errno %d <%s>", signals[i], i, errno, strerror(errno));
            EXIT(1);
        }
    }
    if (detect_cpu() != 0) {
        TRACE_ERROR("CPU type unsupported");
        EXIT(1);
    }
    for (i = optind; i < argc; i++) {
        name = NULL;
        size = 0;
        global = 0;
        options = argv[i];
        while (*options != '\0') {
            switch (getsubopt(&options, area_tokens, &value)) {
            case AREA_NAME:
                if (value == NULL) {
                    TRACE_ERROR("NVRAM \"name\" parameter needs a value");
                    EXIT(1);
                }
                name = value;
                break;
            case AREA_SIZE:
                if (value == NULL) {
                    TRACE_ERROR("NVRAM \"size\" parameter needs a value");
                    EXIT(1);
                }
                size = strtoull(value, NULL, 0);
                size = (size & 0x3ffff) << 10;
                break;
            case AREA_GLOBAL:
                if (value != NULL) {
                    TRACE_ERROR("NVRAM \"global\" parameter does not accept a value");
                    EXIT(1);
                }
                global = 1;
                break;
            }
        }
        if (name == NULL || size == 0) {
            TRACE_ERROR("name and/or size of NVRAM area was not given");
            EXIT(1);
        }
        TRACE_DEBUG("NVRAM name=%s,size=%lld%s", name, size, global ? ",global" : "");
        if (map_nvram(name, size, global) != 0) {
            TRACE_ERROR("Mapping NVRAM failed '%s', size:%lldk", name, size >> 10);
            EXIT(1);
        }
    }
    TRACE_DEBUG("NVRAM name=%s,size=%d", ".guard", guard_size);
    if (map_nvram(".guard", guard_size, 0) != 0) {
        TRACE_ERROR("Mapping NVRAM failed '%s', size:%dk", ".guard", guard_size >> 10);
        EXIT(1);
    }
    if (check_guard(&selfrefresh_state) != 0) {
        if (config.verbose > 1)
            slogf(NVRAM_SLOG_CODE, config.severity | _SLOG_ERROR, "%s: Guard RAM check failed: %s", strerror(errno));
        EXIT(1);
    }
    if ((dpp = dispatch_create()) == NULL) {
        TRACE_ERROR("Unable to allocate dispatch handle");
        EXIT(1);
    }
    memset(&resmgr_attr, 0, sizeof(resmgr_attr));
    attr.mount = &nvram_mount;
    resmgr_attr.nparts_max = 3;
    resmgr_attr.msg_max_size = 512;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
    connect_funcs.open = io_open;
    io_funcs.devctl = io_devctl;
    io_funcs.close_ocb = io_close_ocb;
    iofunc_attr_init(&attr, S_IFNAM | 0444, NULL, NULL);
    attr.nbytes = 1;
    snprintf(path, sizeof(path), "%s/%s", device_dir, control_name);
    if (resmgr_attach(dpp, &resmgr_attr, path, _FTYPE_ANY, 0, &connect_funcs, &io_funcs, &attr) == -1) {
        TRACE_ERROR("Unable to attach name");
        EXIT(1);
    }
    TRACE_DEBUG("Attached device Path = %s", path);
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "NVRAM-Start message loop");
    ctp = dispatch_context_alloc(dpp);
    do {
        if ((ctp = dispatch_block(ctp)) == NULL) {
            TRACE_ERROR("dispatch_block failed: %s", strerror(errno));
            ret = -1;
        } else if ((ret = dispatch_handler(ctp)) != 0) {
            TRACE_ERROR("dispatch_handler: %s", strerror(errno));
        }
    } while (ret == 0);
    TRACE_NOTICE("terminate");
    EXIT(0);
    return 0;
}
