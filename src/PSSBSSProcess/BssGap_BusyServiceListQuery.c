/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    void *owner;
};

struct BssGapBusyList {
    void *call;
    void *services;
    void *versions;
};

extern struct BssGap bssgap __asm__("d_083b7f54");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_service_list[] __asm__("s_0835f7f0");
extern const char s_version_list[] __asm__("s_08365204");
extern const char s_bs_create[] __asm__("s_08365e50");
extern const char s_bs_initSvc[] __asm__("s_08365e90");
extern const char s_bs_initVer[] __asm__("s_08365ed8");
extern const char s_bs_appendSvc[] __asm__("s_08365f20");
extern const char s_bs_appendVer[] __asm__("s_08365f68");
extern const char s_bs_common[] __asm__("s_08365fb0");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_AppendFV(void *gcf, void *fv) __asm__("FUN_080471ac");
int BssGap_RespCommon(void *x, const char *error) __asm__("FUN_081aa30c");

void BssGap_BusyServiceListQuery(void *req) __asm__("FUN_081b0034");

void BssGap_BusyServiceListQuery(void *req)
{
    struct BssGapBusyList busy;

    busy.call = 0;
    busy.services = 0;
    busy.versions = 0;
    if (GCFStruct_CreateRespHeader(req, &busy.call) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bs_create);
    else if (GCFStruct_InitListFV(&busy.services, s_service_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bs_initSvc);
    else if (GCFStruct_InitListFV(&busy.versions, s_version_list) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bs_initVer);
    else if (GCFStruct_AppendFV(busy.call, busy.services) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bs_appendSvc);
    else if (GCFStruct_AppendFV(busy.call, busy.versions) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bs_appendVer);
    else if (BssGap_RespCommon(&busy, s_GAP_ERROR_BUSY) == 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bs_common);
}
