#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include <sys/neutrino.h>
#include <sys/stat.h>
#include <sys/trace.h>
#include <unistd.h>

#include "hblog.h"
#include "layermanager.h"
#include "options.h"
#include "resmgr.h"
#include "splashscreen.h"
#include "surfacecache.h"

extern char deviceName[256] __asm__("d_080542cc");
extern Chip graphicChip __asm__("d_080543cc");
extern int maxMemory __asm__("d_080543d0");
extern CacheMode surfaceCacheMode __asm__("d_080543d4");
extern int signals[] __asm__("d_080543dc");
extern char splashScreen[256] __asm__("d_0805ae14");
extern char *const optionNames[] __asm__("d_080518a0");

int main(int argc, char **argv) __asm__("main");

static inline int splitPair(char *text, int *first, int *second)
{
    char *separator = strchr(text, '-');

    if (separator == NULL)
        return 0;
    separator++;
    *first = strtol(text, NULL, 0);
    *second = strtol(separator, NULL, 0);
    return 1;
}

static inline char *trimLine(char *text)
{
    char *start = NULL;

    while (*text == ' ' || *text == '\t')
        text++;
    if (*text == '\r' || *text == 26 || *text == '\0' || *text == '\n' || *text == '#')
        return start;
    start = text;
    while (*text == '\r' || *text == 26 || (*text != '\0' && *text != '\n' && *text != '#'))
        text++;
    *text = '\0';
    return start;
}

static inline __attribute__((always_inline)) int readConfigFile(const char *filename)
{
    FILE *file = NULL;
    char *value = NULL;
    char line[256];

    if (filename != NULL) {
        file = fopen(filename, "r");
        if (file != NULL) {
            while (fgets(line, sizeof(line), file) != NULL) {
                char *option = trimLine(line);
                int index;
                if (option == NULL)
                    continue;
                index = parseOption(option, optionNames, &value);
                if (index == -1) {
                    hb_error("readConfigFile: Option %s is invalid or has wrong syntax", option);
                    continue;
                }
                switch (index) {
                case 0:
                    strncpy(deviceName, value, 255);
                    break;
                case 1:
                    strcpy(splashScreen, value);
                    break;
                case 2: {
                    char *name = value;
                    if (strcmp(name, "CORAL") == 0) {
                        graphicChip = CHIP_CORAL;
                        setChip(CHIP_CORAL);
                    } else if (strcmp(name, "CARMINE") == 0) {
                        graphicChip = CHIP_CARMINE;
                        setChip(CHIP_CARMINE);
                    } else if (strcmp(name, "FPGA") == 0) {
                        graphicChip = CHIP_FPGA;
                        setChip(CHIP_FPGA);
                    } else if (strcmp(name, "EMP") == 0) {
                        graphicChip = CHIP_EMP;
                        setChip(CHIP_EMP);
                    } else if (strcmp(name, "WINSIM") == 0) {
                        graphicChip = CHIP_WINSIM;
                        setChip(CHIP_WINSIM);
                    } else if (strcmp(name, "VMWARE") == 0) {
                        graphicChip = CHIP_VMWARE;
                        setChip(CHIP_VMWARE);
                    } else if (strcmp(name, "ATLAS") == 0) {
                        graphicChip = CHIP_ATLAS;
                        setChip(CHIP_ATLAS);
                    } else if (strcmp(name, "CARMINE16") == 0) {
                        graphicChip = CHIP_CARMINE16;
                        setChip(CHIP_CARMINE16);
                    } else if (strcmp(name, "CARMINE24") == 0) {
                        graphicChip = CHIP_CARMINE24;
                        setChip(CHIP_CARMINE24);
                    } else if (strcmp(name, "FPGA16") == 0) {
                        graphicChip = CHIP_FPGA16;
                        setChip(CHIP_FPGA16);
                    } else {
                        hb_error("readConfigFile: Unknown graphic chip '%s'", value);
                        setChip(CHIP_UNKNOWN);
                        return 0;
                    }
                    break;
                }
                case 3: {
                    int cid;
                    int source;
                    if (splitPair(value, &cid, &source))
                        setVideoSource(cid, source);
                    break;
                }
                case 4:
                    setEmpOption(strtol(value, NULL, 0));
                    break;
                case 5: {
                    int display;
                    int layer;
                    if (splitPair(value, &display, &layer))
                        setFirstLayer(display, layer);
                    break;
                }
                case 6:
                    setBackgroundDisabled(strtol(value, NULL, 0));
                    break;
                case 7:
                    setMergeDisabled(strtol(value, NULL, 0));
                    break;
                case 8:
                    maxMemory = strtol(value, NULL, 0);
                    break;
                case 9: {
                    char *mode = value;
                    if (strcmp(mode, "NORMAL") == 0)
                        surfaceCacheMode = CACHE_NORMAL;
                    else if (strcmp(mode, "LIMIT_BY_MEMORY") == 0)
                        surfaceCacheMode = CACHE_LIMIT_BY_MEMORY;
                    else if (strcmp(mode, "LIMIT_BY_ENTRY") == 0)
                        surfaceCacheMode = CACHE_LIMIT_BY_ENTRY;
                    break;
                }
                case 10:
                    setMaxDisplays(strtol(value, NULL, 0));
                    break;
                case 11:
                    setUpdatePriority(strtol(value, NULL, 0));
                    break;
                case 12:
                    setZone(strtol(value, NULL, 0));
                    break;
                case 13:
                    setAlwaysCache(strtol(value, NULL, 0));
                    break;
                case 14:
                    setDumpOnAllocate(strtol(value, NULL, 0));
                    break;
                case 15:
                    setDummySplash(strtol(value, NULL, 0));
                    break;
                }
            }
        } else {
            hb_error("readConfigFile: Could not open config file '%s'", filename);
            return 0;
        }
    } else {
        hb_error("readConfigFile: No config file specified");
        return 0;
    }
    fclose(file);
    return 1;
}

int main(int argc, char **argv)
{
    resmgr_attr_t resmgrAttr;
    resmgr_connect_funcs_t connectFuncs;
    resmgr_io_funcs_t ioFuncs;
    iofunc_attr_t attr;
    dispatch_t *dispatch;
    dispatch_context_t *context;
    int configured = 0;
    int i;

    splashScreen[0] = '\0';
    hb_process_started();
    for (i = 0; signals[i] != 0; i++) {
        if (signal(signals[i], signalHandler) == SIG_ERR) {
            hb_error("main: Could not attach signal %d (entry %d) errno %d <%s>", signals[i], i, errno,
                     strerror(errno));
            hb_process_terminated();
            return -1;
        }
    }
    while ((i = getopt(argc, argv, "vs:c:")) != -1) {
        switch (i) {
        case 'v':
            debugOutput = 1;
            break;
        case 'c':
            if (!readConfigFile(optarg))
                exit(0);
            configured = 1;
            break;
        default:
            hb_process_terminated();
            return -1;
        }
    }
    setVerbose(debugOutput);
    if (!configured) {
        hb_error("main: No config file specified");
        hb_process_terminated();
        return -1;
    }
    cacheInit(surfaceCacheMode, maxMemory);
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, "Before initGF");
    if (!initGF()) {
        hb_process_terminated();
        return -1;
    }
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, "After initGF");
    startSplashScreen(splashScreen, graphicChip);
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, "Before resource");
    dispatch = dispatch_create();
    if (dispatch == NULL) {
        hb_error("main: Unable to allocate dispatch handle");
        hb_process_terminated();
        return -1;
    }
    memset(&resmgrAttr, 0, sizeof(resmgrAttr));
    resmgrAttr.nparts_max = 1;
    resmgrAttr.msg_max_size = 2048;
    iofunc_attr_init(&attr, S_IFNAM | 0666, NULL, NULL);
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connectFuncs, _RESMGR_IO_NFUNCS, &ioFuncs);
    ioFuncs.devctl = (void *)devCtlHandler;
    ioFuncs.unblock = (void *)unblockHandler;
    ioFuncs.read = (void *)dataReadHandler;
    ioFuncs.write = (void *)dataWriteHandler;
    if (resmgr_attach(dispatch, &resmgrAttr, deviceName, _FTYPE_ANY, 0, &connectFuncs, &ioFuncs, &attr) < 0) {
        hb_error("main: Unable to attach name: %s", strerror(errno));
        hb_process_terminated();
        return -1;
    }
    context = dispatch_context_alloc(dispatch);
    TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 273, "After resource");
    pendingReplies = intMapCreate(256);
    hb_info("Layermanager started");
    do {
        context = dispatch_block(context);
        if (context != NULL && dispatch_handler(context) != 0 && errno != ETIMEDOUT)
            hb_error("main-dispatch_handler: Error %s", strerror(errno));
    } while (context != NULL);
    stopSplashScreen();
    intMapDestroy(pendingReplies);
    terminateGF();
    hb_process_terminated();
    return -1;
}
