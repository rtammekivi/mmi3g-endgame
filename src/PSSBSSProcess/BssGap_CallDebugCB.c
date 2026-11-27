/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Gcf;

struct BssGap {
    void *owner;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

extern const char s_BSS_OK[] __asm__("s_0835df58");
extern const char s_db_inval_comp[] __asm__("s_0835df60");
extern const char s_db_inval_call[] __asm__("s_0835df8c");
extern const char s_db_create[] __asm__("s_0835dfb0");
extern const char s_debug_mode[] __asm__("s_0835dfe4");
extern const char s_db_getident[] __asm__("s_0835dff0");
extern const char s_HCI_DEBUG_ON[] __asm__("s_0835e040");
extern const char s_HCI_DEBUG_OFF[] __asm__("s_0835e054");
extern const char s_ERROR_INV_PARAM[] __asm__("s_0835e068");
extern const char s_result[] __asm__("s_0835d298");
extern const char s_db_append[] __asm__("s_0835e07c");
extern const char s_db_send[] __asm__("s_0835e0c8");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(struct Gcf *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, struct Gcf *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(struct Gcf *gcf) __asm__("FUN_08047c2c");
int GCFStruct_CreateRespHeader(void *req, struct Gcf **resp) __asm__("FUN_080489a0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void hci_monitorSetMode(int mode) __asm__("FUN_081e2554");
void BSS_Lock(void) __asm__("FUN_081a8e2c");
void BSS_Unlock(void) __asm__("FUN_081a8e4c");

int BssGap_CallDebugCB(struct BssGap *g, void *req) __asm__("FUN_081aa3f0");

int BssGap_CallDebugCB(struct BssGap *g, void *req)
{
    const char *res = s_BSS_OK;
    struct Gcf *resp = 0;
    const char *mode = 0;
    BSS_Lock();
    if (g != &bssgap)
        CDispatcher_SendError2Router(bssgap.owner, s_db_inval_comp);
    else if (req == 0)
        CDispatcher_SendError2Router(g->owner, s_db_inval_call);
    else if (GCFStruct_CreateRespHeader(req, &resp) != 0)
        CDispatcher_SendError2Router(g->owner, s_db_create);
    else {
        if (GCFStruct_GetIdentifier(req, s_debug_mode, &mode) != 0) {
            CDispatcher_SendError2Router(g->owner, s_db_getident);
            res = s_ERROR_INV_PARAM;
        } else if (StarRec_PAL_strcmp(mode, s_HCI_DEBUG_ON) == 0)
            hci_monitorSetMode(1);
        else if (StarRec_PAL_strcmp(mode, s_HCI_DEBUG_OFF) == 0)
            hci_monitorSetMode(0);
        else
            res = s_ERROR_INV_PARAM;
        if (GCFStruct_AppendIdentFV(resp, s_result, res) != 0)
            CDispatcher_SendError2Router(bssgap.owner, s_db_append);
        if (CDispatcher_SendGCFStruct2Router(bssgap.owner, resp) != 0) {
            CDispatcher_SendError2Router(bssgap.owner, s_db_send);
            GCFStruct_FreeGCFStruct(resp);
        }
    }
    BSS_Unlock();
    return 0;
}
