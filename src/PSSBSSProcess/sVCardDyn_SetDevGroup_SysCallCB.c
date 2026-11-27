/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCardDyn {
    void *owner;
    char pad4[8];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct VCardDyn_sysCall {
    struct VCardDyn *m;
    void *resp;
    int devGroup;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int VCardDyn_Common_SysCallResp(struct VCardDyn *m, void *resp, const char *name, const char *value) __asm__("FUN_080a0cc8");
void VCardDyn_GcfMsgMgr_Call_SetDevGroupCB(void) __asm__("FUN_0809be24");

extern const char str_paramError[] __asm__("s_082bd19c");
extern const char msg_noCall[] __asm__("s_082bee04");
extern const char msg_badType[] __asm__("s_082bee4c");
extern const char msg_respFailed[] __asm__("s_082bee88");
extern const char key_devGroup[] __asm__("s_082beee0");
extern const char msg_getIntegerFailed[] __asm__("s_082beef0");
extern const char str_systemError[] __asm__("s_082bd324");
extern const char msg_mallocFailed[] __asm__("s_082bef4c");
extern const char msg_insertFailed[] __asm__("s_082bef9c");
extern const char str_result[] __asm__("s_082bd3d4");
extern const char msg_sendFailed[] __asm__("s_082befe4");

int sVCardDyn_SetDevGroup_SysCallCB(struct VCardDyn *m, int *call) __asm__("FUN_080a1b9c");

int sVCardDyn_SetDevGroup_SysCallCB(struct VCardDyn *m, int *call)
{
    int ret = 0;
    void *resp = 0;
    int *devGroup = 0;
    const char *result = str_paramError;
    struct VCardDyn_sysCall *sc;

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
        if (GCFStruct_GetInteger(call, key_devGroup, &devGroup) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getIntegerFailed);
        } else if ((sc = internStarRec_PAL_malloc(sizeof(*sc))) == 0) {
            result = str_systemError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
        } else {
            StarRec_PAL_memset(sc, 0, sizeof(*sc));
            sc->m = m;
            sc->resp = resp;
            sc->devGroup = *devGroup;
            if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, call[2], sc, VCardDyn_GcfMsgMgr_Call_SetDevGroupCB) != 0) {
                internStarRec_PAL_free(sc);
                result = str_systemError;
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        }
        if (ret == 1) {
            if (VCardDyn_Common_SysCallResp(m, resp, str_result, result) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            }
        }
        ret = 0;
    }
    return ret;
}
