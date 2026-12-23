#include "scp.h"

typedef struct RmssRunInfo {
    int a0;
    const char *type;
    const char *name;
} RmssRunInfo;

typedef struct RmssRunAttr {
    int a0[10];
    long long nbytes;
    int a48[10];
} RmssRunAttr;

typedef struct RmssRunConnect {
    unsigned int nfuncs;
    void *open;
    void *a8[7];
} RmssRunConnect;

typedef struct RmssRunIo {
    unsigned int nfuncs;
    void *read;
    void *write;
    void *close_ocb;
    void *stat;
    void *notify;
    void *devctl;
    void *unblock;
    void *a32[19];
} RmssRunIo;

typedef struct RmssRunResAttr {
    unsigned int flags;
    unsigned int nparts_max;
    unsigned int msg_max_size;
    int a12[5];
} RmssRunResAttr;

typedef struct RmssRun {
    RmssRunAttr attr;
    void *dispatch;
    void *ctx;
    RmssRunConnect connect;
    RmssRunIo io;
    RmssRunResAttr resAttr;
    int rid;
    char cdm[12];
    int state;
    RmssRunInfo *info;
    int a296;
    void *regs;
    void *regCount;
    StarRec_PAL_Thread thread;
    StarRec_PAL_Sema sema;
    int stop;
    int a320;
    const char *path;
    int size;
    unsigned int msgMax;
} RmssRun;

typedef struct RmssRunChannel {
    int a0[4];
    RmssRun *priv;
} RmssRunChannel;

extern const char rmssFile2[] __asm__("d_00055c2c") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
void *memset(void *s, int c, unsigned int n);
void *dispatch_create(void);
void *dispatch_context_alloc(void *dpp);
void iofunc_func_init(unsigned int nconnect, RmssRunConnect *connect, unsigned int nio, RmssRunIo *io);
void iofunc_attr_init(RmssRunAttr *attr, int mode, void *dattr, void *info);
int resmgr_attach(void *dpp, RmssRunResAttr *attr, const char *path, int type, unsigned int flags,
                  RmssRunConnect *connect, RmssRunIo *io, void *handle);
int GCFChannel_SendCtrlRegs(void *chan, void *regs, void *count, const char *name, const char *type, int flags);
int GCFChannel_SendCtrlRegf(void *chan, const char *name);
int sRmss_RmOpen(void) __asm__("FUN_0003b11c") __attribute__((visibility("hidden")));
int sRmss_RmClose(void) __asm__("FUN_0003af94") __attribute__((visibility("hidden")));
int sRmss_RmDispatchThread(void *arg) __asm__("FUN_0003ab44") __attribute__((visibility("hidden")));
int sRmssSub_RmRead(void) __asm__("FUN_0003d34c");
int sRmssSub_RmWrite(void) __asm__("FUN_0003d5c8");
int sRmssSub_RmDevCtl(void) __asm__("FUN_0003d8e4");
int sRmssSub_RmUnblock(void) __asm__("FUN_0003dc0c");
int sRmss_Detach(RmssRun *p) __asm__("FUN_0003b474");
int sRmss_ChRun(RmssRunChannel *c) __asm__("FUN_0003b7a8");

static __inline__ int sRmss_Attach(RmssRun *p)
{
    int ret = 0;

    p->dispatch = dispatch_create();
    if (p->dispatch == NULL) {
        CDM_ThrowMsg(p->cdm, "sRmss_Attach(): dispatch_create() failed.", rmssFile2, 1953, 1, 1);
        ret = 5;
    } else {
        memset(&p->resAttr, 0, sizeof(p->resAttr));
        p->resAttr.nparts_max = 0;
        p->resAttr.msg_max_size = p->msgMax;
        iofunc_func_init(8, &p->connect, 26, &p->io);
        p->connect.open = sRmss_RmOpen;
        p->io.write = sRmssSub_RmWrite;
        p->io.read = sRmssSub_RmRead;
        p->io.devctl = sRmssSub_RmDevCtl;
        p->io.unblock = sRmssSub_RmUnblock;
        p->io.close_ocb = sRmss_RmClose;
        iofunc_attr_init(&p->attr, 20918, NULL, NULL);
        p->attr.nbytes = p->size;
        p->rid = resmgr_attach(p->dispatch, &p->resAttr, p->path, 0, 0, &p->connect, &p->io, p);
        if (p->rid == -1) {
            CDM_ThrowMsg(p->cdm, "sRmss_Attach(): resmgr_attach() failed.", rmssFile2, 2020, 1, 1);
            ret = 5;
        } else {
            p->ctx = dispatch_context_alloc(p->dispatch);
            if (p->ctx == NULL) {
                CDM_ThrowMsg(p->cdm, "sRmss_Attach(): dispatch_context_alloc() failed.", rmssFile2, 2033, 1, 1);
                ret = 5;
            }
            if (StarRec_PAL_ThreadCreate(p->thread, sRmss_RmDispatchThread, p) != 0) {
                CDM_ThrowMsg(p->cdm, "sRmss_Attach(): StarRec_PAL_ThreadCreate() failed.", rmssFile2, 2042, 1, 1);
                ret = 5;
            } else if (StarRec_PAL_SemaWait(p->sema) != 0) {
                CDM_ThrowMsg(p->cdm, "sRmss_Attach(): StarRec_PAL_SemaWait() failed.", rmssFile2, 2053, 1, 1);
                ret = 5;
            }
        }
        if (ret != 0) {
            sRmss_Detach(p);
        }
    }
    return ret;
}

int sRmss_ChRun(RmssRunChannel *c)
{
    int ret = 0;
    RmssRun *p;

    if (c == NULL) {
        CDM_ThrowMsg(c, "sRmss_ChRun(): invalid parameter \"pChannel\".", rmssFile2, 390, 1, 1);
        ret = 2;
    } else if (c->priv == NULL) {
        CDM_ThrowMsg(c->priv, "sRmss_ChRun(): invalid parameter \"pChannel->privateData\".", rmssFile2, 396, 1, 1);
        ret = 2;
    } else {
        p = c->priv;
        if (p->state != 1) {
            CDM_ThrowMsg(p->cdm, "sRmss_ChRun(): invalid channel state: \"CHANNEL_STATE_RUNNING\".", rmssFile2, 412, 1,
                         1);
            ret = 4;
        } else if (GCFChannel_SendCtrlRegs(p->cdm, p->regs, p->regCount, p->info->name, p->info->type, 0) != 0) {
            CDM_ThrowMsg(p->cdm, "sRmss_ChRun(): GCFChannel_SendCtrlRegs() failed.", rmssFile2, 426, 1, 1);
            ret = 4;
        } else if (sRmss_Attach(p) != 0) {
            CDM_ThrowMsg(p->cdm, "sRmss_ChRun(): sRmss_Attach() failed.", rmssFile2, 435, 1, 1);
            ret = 4;
        } else if (GCFChannel_SendCtrlRegf(p->cdm, p->info->name) != 0) {
            CDM_ThrowMsg(p->cdm, "sRmss_ChRun(): GCFChannel_SendCtrlRegf() failed.", rmssFile2, 445, 1, 1);
            ret = 4;
        } else {
            p->state = 0;
        }
        if (ret != 0) {
            sRmss_Detach(p);
        }
    }
    return ret;
}
