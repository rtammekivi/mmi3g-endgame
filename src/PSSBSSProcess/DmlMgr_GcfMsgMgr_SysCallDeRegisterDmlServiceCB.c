/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

struct DmlServiceEntry {
    char addr[18];
    char services[8][80];
};

struct DmlMgr {
    void *owner;
    void *cfg;
    struct DmlMgrDeviceList *devList;
    struct DmlServiceEntry *svcTable;
    char pad10[0x18 - 0x10];
    char name[0x30 - 0x18];
    const char *path;
    unsigned int nSvc;
};

struct DmlMgr_deregCtx {
    struct DmlMgr *m;
    void *req;
    char addr[18];
    char service[80];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int DmlMgr_Common_SysCallResp(struct DmlMgr *m, void *resp, const char *name, const char *value) __asm__("FUN_0804bb1c");

extern const char dml_ok[] __asm__("s_0823f644");
extern const char dml_error[] __asm__("s_0823f650");
extern const char id_result[] __asm__("s_0823f660");
extern const char msg_invalidAddr[] __asm__("s_0823fa98");
extern const char msg_invalidService[] __asm__("s_0823fad8");
extern const char msg_serviceNotFound[] __asm__("s_0823fb14");
extern const char msg_deviceNotFound[] __asm__("s_0823fb54");
extern const char msg_appendFailed[] __asm__("s_0823fb98");
extern const char msg_sendFailed[] __asm__("s_0823fbfc");
extern const char msg_respFailed[] __asm__("s_0823fc68");
extern const char msg_aborted[] __asm__("s_0823fccc");
extern const char msg_discarded[] __asm__("s_0823fd30");

void DmlMgr_GcfMsgMgr_SysCallDeRegisterDmlServiceCB(void *arg, int status) __asm__("FUN_08049f28");

static int sDmlMgr_RemoveDmlService(struct DmlMgr *m, const char *addr, const char *service)
{
    _Bool found = 0;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int used;

    if (addr == 0)
        CDispatcher_SendError2Router(m->owner, msg_invalidAddr);
    else if (service == 0)
        CDispatcher_SendError2Router(m->owner, msg_invalidService);
    else {
        i = 0;
        while ((i < m->nSvc) & !found) {
            if (StarRec_PAL_strcmp(m->svcTable[i].addr, addr) == 0)
                found = 1;
            else
                i++;
        }
        if (found == 1) {
            used = 0;
            k = 8;
            for (j = 0; j < 8; j++) {
                if (StarRec_PAL_strlen(m->svcTable[i].services[j]) != 0)
                    used++;
                if (StarRec_PAL_strcmp(m->svcTable[i].services[j], service) == 0)
                    k = j;
            }
            if (k < 8) {
                StarRec_PAL_memset(m->svcTable[i].services[k], 0, 80);
                if (used == 1)
                    StarRec_PAL_memset(m->svcTable, 0, sizeof(struct DmlServiceEntry));
            } else
                CDispatcher_SendError2Router(m->owner, msg_serviceNotFound);
        } else
            CDispatcher_SendError2Router(m->owner, msg_deviceNotFound);
    }
    return found;
}

void DmlMgr_GcfMsgMgr_SysCallDeRegisterDmlServiceCB(void *arg, int status)
{
    struct DmlMgr_deregCtx *ctx = arg;
    const char *result = dml_ok;
    _Bool ret;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            ret = sDmlMgr_RemoveDmlService(ctx->m, ctx->addr, ctx->service);
            if (StarRec_PAL_strcmp(ctx->addr, ctx->m->name) == 0) {
                DmlMgrDeviceList_Remove(ctx->m->devList, ctx->addr);
                DmlMgrDeviceList_Save(ctx->m->devList, ctx->m->path);
            }
            if (ret != 1)
                result = dml_error;
            if (GCFStruct_AppendIdentFV(ctx->req, id_result, result) != 0) {
                GCFStruct_FreeGCFStruct(ctx->req);
                CDispatcher_SendError2Router(ctx->m->owner, msg_appendFailed);
            } else if (CDispatcher_SendGCFStruct2Router(ctx->m->owner, ctx->req) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_sendFailed);
            else
                ctx->req = 0;
        } else if (status == 2) {
            if (DmlMgr_Common_SysCallResp(ctx->m, ctx->req, id_result, dml_error) != 0)
                CDispatcher_SendError2Router(ctx->m->owner, msg_respFailed);
            else
                ctx->req = 0;
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_aborted);
        } else
            CDispatcher_SendInfo2Router(ctx->m->owner, msg_discarded);
    }
    if (ctx->req != 0)
        GCFStruct_FreeGCFStruct(ctx->req);
    internStarRec_PAL_free(ctx);
}
