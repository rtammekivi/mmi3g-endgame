/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Gcf;

struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

extern const char s_error[] __asm__("s_0835de5c");
extern const char s_rc_append[] __asm__("s_0835de64");
extern const char s_rc_send[] __asm__("s_0835deb0");
extern const char s_bc_create[] __asm__("s_0835deec");
extern const char s_GAP_ERROR_BUSY[] __asm__("s_0835df20");
extern const char s_bc_resp[] __asm__("s_0835df34");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(struct Gcf *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, struct Gcf *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(struct Gcf *gcf) __asm__("FUN_08047c2c");
int GCFStruct_CreateRespHeader(void *req, struct Gcf **resp) __asm__("FUN_080489a0");

int BssGap_RespCommon(struct Gcf **gcf, const char *error) __asm__("FUN_081aa30c");
void BssGap_BusyCommon(void *req) __asm__("FUN_081aa394");

int BssGap_RespCommon(struct Gcf **gcf, const char *error)
{
    int ret = 0;
    if (GCFStruct_AppendIdentFV(*gcf, s_error, error) != 0) {
        GCFStruct_FreeGCFStruct(*gcf);
        *gcf = 0;
        CDispatcher_SendError2Router(bssgap.owner, s_rc_append);
    } else if (CDispatcher_SendGCFStruct2Router(bssgap.owner, *gcf) != 0) {
        GCFStruct_FreeGCFStruct(*gcf);
        *gcf = 0;
        CDispatcher_SendError2Router(bssgap.owner, s_rc_send);
    } else {
        *gcf = 0;
        ret = 1;
    }
    return ret;
}

void BssGap_BusyCommon(void *req)
{
    struct Gcf *resp = 0;
    if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        CDispatcher_SendError2Router(bssgap.owner, s_bc_create);
    else if (!BssGap_RespCommon(&resp, s_GAP_ERROR_BUSY))
        CDispatcher_SendError2Router(bssgap.owner, s_bc_resp);
}
