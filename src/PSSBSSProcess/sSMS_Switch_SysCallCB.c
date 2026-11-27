/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SMS {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct GcfNode {
    struct GcfNode *next;
    char pad4[16];
    void *value;
};

struct SMS_listCall {
    struct SMS *m;
    void *resp;
    int *ids;
    int count;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetNextFV4Name(void *root, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int SMS_Common_SysCallResp(struct SMS *m, void *resp, const char *name, const char *value) __asm__("FUN_08097df0");
int SmsStorage_fromStr(void *s, int *out) __asm__("FUN_08097a64");
void SMS_GcfMsgMgr_Call_SwitchCB(void) __asm__("FUN_080922d4");

extern const char str_paramError[] __asm__("s_082aea54");
extern const char msg_noCall[] __asm__("s_082b2288");
extern const char msg_badType[] __asm__("s_082b22c8");
extern const char msg_respFailed[] __asm__("s_082b22f8");
extern const char key_list[] __asm__("s_082aeb40");
extern const char msg_getListFailed[] __asm__("s_082b2344");
extern const char msg_countFailed[] __asm__("s_082b23ac");
extern const char msg_emptyList[] __asm__("s_082b23fc");
extern const char str_systemError[] __asm__("s_082aec5c");
extern const char msg_mallocFailed[] __asm__("s_082b2440");
extern const char msg_callocFailed[] __asm__("s_082b2484");
extern const char msg_idFailed[] __asm__("s_082b24c8");
extern const char msg_insertFailed[] __asm__("s_082b2508");
extern const char str_result[] __asm__("s_082aed98");
extern const char msg_sendFailed[] __asm__("s_082b2544");

int sSMS_Switch_SysCallCB(struct SMS *m, int *call) __asm__("FUN_08099fcc");

int sSMS_Switch_SysCallCB(struct SMS *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    const char *result = str_paramError;
    int count = 0;
    struct GcfNode *list = 0;
    struct SMS_listCall *sc;
    struct GcfNode *e;
    int i = 0;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (call[0] != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetNextFV4Name((void *)call[6], key_list, &list) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getListFailed);
        } else if (GCFStruct_CountListElements(list, &count) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_countFailed);
        } else if (count == 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_emptyList);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else if ((sc->ids = internStarRec_PAL_calloc(count, 4)) == 0) {
            internStarRec_PAL_free(sc);
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_callocFailed);
        } else {
            sc->m = m;
            sc->resp = resp;
            sc->count = count;
            e = list->value;
            while (e != 0) {
                if (SmsStorage_fromStr(e->value, &sc->ids[i]) != 0) {
                    ret = 1;
                    internStarRec_PAL_free(sc->ids);
                    internStarRec_PAL_free(sc);
                    e = 0;
                    result = str_systemError;
                    CDispatcher_SendError2Router(m->owner, msg_idFailed);
                } else {
                    e = e->next;
                    i++;
                }
            }
            if (ret == 0 && GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, SMS_GcfMsgMgr_Call_SwitchCB) != 0) {
                ret = 1;
                internStarRec_PAL_free(sc->ids);
                internStarRec_PAL_free(sc);
                result = str_systemError;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (SMS_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
