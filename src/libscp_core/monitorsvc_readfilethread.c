#include "scp.h"

typedef struct LogReadMonitor {
    void *disp;
    char a4[84];
    int fd;
    char a92[48];
    int run;
} LogReadMonitor;

typedef struct LogReadCtx {
    void *readSet;
    void *writeSet;
    char *buf;
    void *decollator;
    unsigned int block;
    unsigned int count;
} LogReadCtx;

int CDispatcher_SendError2Router(void *d, const char *text);
void *memset(void *s, int c, unsigned int n);
int StarRec_PAL_FdSetInit(LogReadCtx *sets);
int StarRec_PAL_FdSetDeInit(LogReadCtx *sets);
int StarRec_PAL_getErrNo(void);
void StarRec_PAL_fd_zero(void *set);
void StarRec_PAL_fd_set(int fd, void *set);
int StarRec_PAL_select(int nfds, void *rd, void *wr, void *ex, void *timeout);
int StarRec_PAL_read(int fd, char *buf, unsigned int size);
int GCFDecollator_Init(void **pd, void (*cb)(void), void *arg, unsigned int *block, unsigned int *count);
int GCFDecollator_DeInit(void **pd);
int GCFDecollator_NewData(void *d, const char *data, unsigned int len);
void sMonitorSvc_LogFileMsg(void) __asm__("FUN_000198f0") __attribute__((visibility("hidden")));
int sMonitorSvc_ReadFileThread(LogReadMonitor *m) __asm__("FUN_00019240");

static const char fdSetInitFailed[] __attribute__((aligned(4))) = "readFileThread(): StarRec_PAL_FdSetInit() failed";
static const char callocFailed[] __attribute__((aligned(4))) = "readFileThread(): StarRec_PAL_calloc() failed";
static const char decollatorInitFailed[] __attribute__((aligned(4))) = "readFileThread(): GCFDecollator_Init() failed";
static const char selectFailed[] __attribute__((aligned(4))) =
    "monitorSvcLogFileRead_read_pal(): select() returned error.";
static const char selectUnknown[] __attribute__((aligned(4))) =
    "monitorSvcLogFileRead_read_pal(): select() returned unknown error.";
static const char readFailed[] __attribute__((aligned(4))) = "monitorSvcLogFileRead_read_pal(): read() returned error.";
static const char newDataFailed[] __attribute__((aligned(4))) =
    "monitorSvcLogFileRead_read_pal(): GCFDecollator_NewData() failed";
static const char readPalFailed[] __attribute__((aligned(4))) = "readFileThread(): monitorSvcLogFileRead_read error.";
static const char decollatorDeInitFailed[] __attribute__((aligned(4))) =
    "readFileThread(): GCFDecollator_DeInit() failed";

static __inline__ char monitorSvcLogFileRead_read_pal(LogReadMonitor *m, LogReadCtx *ctx, void *timeout)
{
    int fd = m->fd;
    void *rd = ctx->readSet;
    void *wr = ctx->writeSet;
    int ret = 0;
    int nfds = 0;
    int rc;
    int e;

    StarRec_PAL_memset(ctx->buf, 0, 1024);
    StarRec_PAL_fd_zero(rd);
    StarRec_PAL_fd_set(fd, rd);
    StarRec_PAL_fd_zero(wr);
    StarRec_PAL_fd_set(fd, wr);
    if (fd >= 0) {
        nfds = fd + 1;
    }
    rc = StarRec_PAL_select(nfds, rd, NULL, wr, timeout);
    if (rc != 0) {
        if (rc < 0) {
            e = StarRec_PAL_getErrNo();
            if ((e == 9) | (e == 32)) {
                CDispatcher_SendError2Router(m->disp, selectFailed);
                ret = 1;
            } else {
                CDispatcher_SendError2Router(m->disp, selectUnknown);
                ret = 1;
            }
        } else {
            rc = StarRec_PAL_read(fd, ctx->buf, 1024);
            if (rc < 0) {
                CDispatcher_SendError2Router(m->disp, readFailed);
                ret = 1;
            } else if (rc > 0) {
                rc = GCFDecollator_NewData(ctx->decollator, ctx->buf, rc);
                if (rc != 0 && rc != 1) {
                    CDispatcher_SendError2Router(m->disp, newDataFailed);
                }
            }
        }
    }
    return ret;
}

int sMonitorSvc_ReadFileThread(LogReadMonitor *m)
{
    int ret = 0;
    int rc;
    LogReadCtx ctx;
    void *timeout = NULL;

    memset(&ctx, 0, sizeof(ctx));
    if (m == NULL) {
        ret = 1;
    } else {
        ctx.readSet = NULL;
        ctx.writeSet = NULL;
        ctx.buf = NULL;
        ctx.decollator = NULL;
        ctx.block = 0;
        ctx.count = 0;
        StarRec_PAL_FdSetInit(&ctx);
        if (StarRec_PAL_getErrNo() != 0) {
            CDispatcher_SendError2Router(m->disp, fdSetInitFailed);
            ret = 1;
        } else {
            ctx.buf = internStarRec_PAL_calloc(1024, 1);
            if (ctx.buf == NULL) {
                CDispatcher_SendError2Router(m->disp, callocFailed);
                ret = 1;
            } else if (GCFDecollator_Init(&ctx.decollator, sMonitorSvc_LogFileMsg, m, &ctx.block, &ctx.count) != 0) {
                CDispatcher_SendError2Router(m->disp, decollatorInitFailed);
                ret = 1;
            } else {
                StarRec_PAL_msleep(100);
                while (m->run == 1) {
                    rc = monitorSvcLogFileRead_read_pal(m, &ctx, timeout);
                    if (rc != 0) {
                        CDispatcher_SendError2Router(m->disp, readPalFailed);
                        StarRec_PAL_msleep(100);
                    }
                    ret = rc;
                    if (ret != 0) {
                        m->run = 0;
                    }
                }
                if (GCFDecollator_DeInit(&ctx.decollator) != 0) {
                    CDispatcher_SendError2Router(m->disp, decollatorDeInitFailed);
                    ret = 1;
                }
            }
            StarRec_PAL_FdSetDeInit(&ctx);
            if (ctx.buf != NULL) {
                internStarRec_PAL_free(ctx.buf);
                ctx.buf = NULL;
            }
        }
    }
    return ret;
}
