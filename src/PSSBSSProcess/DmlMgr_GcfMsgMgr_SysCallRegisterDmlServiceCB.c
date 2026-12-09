/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dmldevlist.h"

struct DmlMgr_service {
    char service[16];
    char syscall[64];
};

struct DmlMgr_dmlService {
    char address[18];
    struct DmlMgr_service svc[8];
};

struct DmlMgr {
    void *owner;
    void *cfg;
    struct DmlMgrDeviceList *devList;
    struct DmlMgr_dmlService *services;
    char pad10[0x34 - 0x10];
    unsigned int nServices;
};

struct DmlMgr_registerCtx {
    struct DmlMgr *m;
    void *req;
    char addr[18];
    char service[16];
    char syscall[64];
};

struct DmlMgr_vendor {
    const char *name;
    const char *prefixes;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int CDispatcher_SendGCFStruct2Router(void *owner, void *resp) __asm__("FUN_08048134");
int GCFStruct_AppendIdentFV(void *resp, const char *ident, const char *fmt, ...) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int DmlMgr_Common_SysCallResp(struct DmlMgr *m, void *resp, const char *name, const char *value) __asm__("FUN_0804bb1c");
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n) __asm__("FUN_08046da0");

extern struct DmlMgr_vendor dml_vendors[] __asm__("d_0839ed2c");
extern const char dml_ok[] __asm__("s_0823f644");
extern const char dml_error[] __asm__("s_0823f650");
extern const char id_result[] __asm__("s_0823f660");
extern const char str_vendorSonyEricsson[] __asm__("s_0823f614");
extern const char msg_vendorAddr[] __asm__("s_0823fed8");
extern const char msg_insertAddr[] __asm__("s_0823ff1c");
extern const char msg_insertService[] __asm__("s_0823ff5c");
extern const char msg_insertSyscall[] __asm__("s_0823ff98");
extern const char msg_noFreeSyscall[] __asm__("s_0823ffd4");
extern const char msg_serviceExists[] __asm__("s_08240010");
extern const char msg_noFreeEntry[] __asm__("s_0824004c");
extern const char msg_appendFailed[] __asm__("s_0824008c");
extern const char msg_sendFailed[] __asm__("s_082400ec");
extern const char msg_respFailed[] __asm__("s_08240154");
extern const char msg_aborted[] __asm__("s_082401b8");
extern const char msg_discarded[] __asm__("s_08240218");

void DmlMgr_GcfMsgMgr_SysCallRegisterDmlServiceCB(void *arg, int status) __asm__("FUN_0804a364");

static __inline__ int sDmlMgr_BTAdrIsAssignedToVendor(struct DmlMgr *m, const char *addr)
{
    int ret = 0;
    int again = 1;
    unsigned int i = 0;
    unsigned int j;
    int more;

    if (addr == 0)
        CDispatcher_SendError2Router(m->owner, msg_vendorAddr);
    else {
        while (again) {
            if (dml_vendors[i].name != 0) {
                more = 1;
                j = 0;
                while (more) {
                    if (StarRec_PAL_strlen(dml_vendors[i].prefixes + j) != 0) {
                        if (StarRec_PAL_strncmp(dml_vendors[i].prefixes + j, addr,
                                                StarRec_PAL_strlen(dml_vendors[i].prefixes + j)) == 0) {
                            more = 0;
                            again = 0;
                            if (StarRec_PAL_strcmp(str_vendorSonyEricsson, dml_vendors[i].name) == 0)
                                ret = 1;
                        }
                        j += 9;
                    } else
                        more = 0;
                }
                i++;
            } else
                again = 0;
        }
    }
    return ret;
}

static __inline__ int sDmlMgr_InsertDmlService(struct DmlMgr *m, const char *addr, const char *service,
                                               const char *syscall)
{
    int ret = 0;
    unsigned int i;
    unsigned int free;
    unsigned int k;
    unsigned int freeSvc;
    register unsigned int s7 __asm__ ("r3");

    if (m != 0) {
        if (addr == 0)
            CDispatcher_SendError2Router(m->owner, msg_insertAddr);
        else if (service == 0)
            CDispatcher_SendError2Router(m->owner, msg_insertService);
        else if (syscall == 0)
            CDispatcher_SendError2Router(m->owner, msg_insertSyscall);
        else {
            i = 0;
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            free = m->nServices;
            while ((i < m->nServices) & !ret) {
                if (free == m->nServices && StarRec_PAL_strlen(m->services[i].address) == 0)
                    free = i;
                if (StarRec_PAL_strcmp(m->services[i].address, addr) == 0)
                    ret = 1;
                else
                    i++;
            }
            if (ret == 1) {
                k = 0;
                freeSvc = 8;
                while (ret & ({ s7 = 7; k <= s7; })) {
                    if (freeSvc == 8 && StarRec_PAL_strlen(m->services[i].svc[k].service) == 0)
                        freeSvc = k;
                    if (StarRec_PAL_strcmp(m->services[i].svc[k].service, service) == 0)
                        ret = 0;
                    else
                        k++;
                }
                if (ret > 0) {
                    if (freeSvc <= s7) {
                        StarRec_PAL_strcpy(m->services[i].svc[freeSvc].service, service);
                        StarRec_PAL_strcpy(m->services[i].svc[freeSvc].syscall, syscall);
                    } else
                        CDispatcher_SendError2Router(m->owner, msg_noFreeSyscall);
                } else
                    CDispatcher_SendError2Router(m->owner, msg_serviceExists);
            } else if (free < m->nServices) {
                register int one __asm__ ("r2");

                StarRec_PAL_strcpy(m->services[free].address, addr);
                StarRec_PAL_strcpy(m->services[free].svc[0].service, service);
                StarRec_PAL_strcpy(m->services[free].svc[0].syscall, syscall);
                one = 1;
                __asm__ ("" : : "r" (one));
                ret = one;
            } else
                CDispatcher_SendError2Router(m->owner, msg_noFreeEntry);
        }
    }
    return ret;
}


void DmlMgr_GcfMsgMgr_SysCallRegisterDmlServiceCB(void *arg, int status)
{
    struct DmlMgr_registerCtx *ctx = arg;
    const char *result = dml_ok;

    if (ctx == 0)
        return;
    if (ctx->m != 0) {
        if (status == 1) {
            if (sDmlMgr_BTAdrIsAssignedToVendor(ctx->m, ctx->addr) == 1)
                DmlMgrDeviceList_Remove(ctx->m->devList, ctx->addr);
            if (sDmlMgr_InsertDmlService(ctx->m, ctx->addr, ctx->service, ctx->syscall) <= 0)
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
