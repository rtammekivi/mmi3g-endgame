#include <libgen.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include "slogcode.h"
#include "flash.h"
#include "adjinfo.h"
#include "uptime.h"
#include "version.h"

#define FILE_NAME "dev-adjmanager.c"

extern int verboseCount __asm__("d_0804b740");
extern resmgr_connect_funcs_t connectFuncs __asm__("d_0804b698");
extern resmgr_io_funcs_t ioFuncs __asm__("d_0804b62c");
extern iofunc_attr_t ioAttr __asm__("d_0804b6c0");

int ioDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08045700");

static void exitHandler(int signo) __asm__("FUN_08044c80");
int main(int argc, char **argv) __asm__("FUN_080450c0");

static void exitHandler(int signo)
{
    exit(0);
}

static int options(int argc, char **argv)
{
    int opt;

    flashMapped = 0;
    verboseCount = 0;
    if (argv == NULL)
        return 1;
    flashBaseAddr = 0;
    flashSize = 0;
    sectorSize = 0;
    dataWidth = 0;
    accessMode = 0;
    while ((opt = getopt(argc, argv, "f:s:b:d:m:cv")) != -1) {
        switch (opt) {
        case 'f':
            flashSize = atoh(optarg);
            break;
        case 's':
            sectorSize = atoh(optarg);
            break;
        case 'b':
            flashBaseAddr = atoh(optarg);
            break;
        case 'd':
            dataWidth = atoh(optarg);
            break;
        case 'm':
            accessMode = atoh(optarg);
            break;
        case 'c':
            cacheEnabled = 1;
            break;
        case 'v':
            verbose = ++verboseCount;
            break;
        }
    }
    if (flashSize == 0 || sectorSize == 0) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s flash- and/or sec-size [%s:%d] ", progname, FILE_NAME, 435);
        return 1;
    }
    if (dataWidth != 32 && dataWidth != 16) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s invalid value for flash data width [%s:%d] ", progname, FILE_NAME, 442);
        return 1;
    }
    if (accessMode > 1) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s inavlid value in option -m [%s:%d] ", progname, FILE_NAME, 449);
        return 1;
    }
    if (verbose > 0)
        printf("%s: flash size given:  0x%08X\n", argv[0], flashSize);
    if (verbose > 0)
        printf("%s: sector size given: 0x%08X\n", argv[0], sectorSize);
    if (verbose > 0)
        printf("%s: flash base given:  0x%08X\n", argv[0], flashBaseAddr);
    if (verbose > 0)
        printf("%s: flash data_width given:  0x%02X -> %02dBit\n", argv[0], dataWidth, dataWidth);
    if (verbose > 0)
        printf("%s: flash access_mode: 0x%08X\n", argv[0], accessMode);
    if (verbose > 0)
        printf("%s: debug level:       0x%08X\n", argv[0], verbose);
    return 0;
}

int main(int argc, char **argv)
{
    resmgr_attr_t attr;
    char text[256];
    dispatch_t *dpp;
    _Uint64t ms;
    dispatch_context_t *ctp;

    if (argv == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s argv given as null pointer [%s:%d] ", progname, FILE_NAME, 153);
        return 1;
    }
    progname = basename(argv[0]);
    slogf(SLOG_TRACE, TRACE_INFO, "%s: started, pid=%d", progname, getpid());
    slogf(SLOG_TRACE, TRACE_DEBUG, "%s: %s", progname, versionString(text, sizeof(text)));
    uptimeStart();
    if (options(argc, argv) != 0) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s invalid option given [%s:%d] ", progname, FILE_NAME, 171);
        return 1;
    }
    slogf(SLOG_TRACE, TRACE_INFO, "%s params:  base:0x%08X size:0x%08X sec_size:0x%08X data_width:0x%08X", progname,
          flashBaseAddr, flashSize, sectorSize, dataWidth);
    signal(SIGHUP, exitHandler);
    signal(SIGINT, exitHandler);
    signal(SIGQUIT, exitHandler);
    signal(SIGKILL, exitHandler);
    signal(SIGTERM, exitHandler);
    dpp = dispatch_create();
    if (dpp == NULL) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s: unable to allocate dispatch handle [%s:%d] ", progname, FILE_NAME, 189);
        return 1;
    }
    memset(&attr, 0, sizeof(attr));
    attr.nparts_max = 1;
    attr.msg_max_size = 4;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connectFuncs, _RESMGR_IO_NFUNCS, &ioFuncs);
    ioFuncs.devctl = ioDevctl;
    iofunc_attr_init(&ioAttr, S_IFCHR | 0666, NULL, NULL);
    ioAttr.nbytes = 1;
    if (resmgr_attach(dpp, &attr, "/dev/adjmanager", _FTYPE_ANY, 0, &connectFuncs, &ioFuncs, &ioAttr) == -1) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s Unable to attach name [%s:%d] ", progname, FILE_NAME, 214);
        return 1;
    }
    ms = uptimeMs();
    slogf(SLOG_TRACE, TRACE_INFO, "%s mounted ( %llu ms) ", progname, ms);
    ctp = dispatch_context_alloc(dpp);
    if (cacheEnabled == 1 && adjustCacheRead(0) != 0) {
        slogf(SLOG_ERROR, TRACE_ERROR, "%s: error: start of dev-adjmanager canceled [%s:%d] ", progname,
              FILE_NAME, 234);
        return 1;
    }
    ms = uptimeMs();
    slogf(SLOG_TRACE, TRACE_INFO, "%s ready ( %llu ms) ", progname, ms);
    while (1) {
        if ((ctp = dispatch_block(ctp)) == NULL) {
            slogf(SLOG_ERROR, TRACE_ERROR, "%s: dispatch_block_err [%s:%d] ", progname, FILE_NAME, 255);
            return 1;
        }
        dispatch_handler(ctp);
    }
}
