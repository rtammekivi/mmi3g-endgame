/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OA {
    void *owner;
    char pad4[4];
    struct gcfMsgMgr *gcfMsgMgr;
};

struct OA_sysCall {
    struct OA *m;
    void *resp;
    int result;
    int devGroupId;
    char device[64];
    char timestamp[20];
    int f100;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
int GCFMsgMgr_InsertSysCall(void *mgr, int id, void *ctx, void (*cb)(void)) __asm__("FUN_080472a8");
int ObjectAccess_Common_SysCallResp(struct OA *m, void *resp, const char *name, const char *value) __asm__("FUN_0806b18c");
void sOA_Device_Add_GcfMsgMgrCB(void) __asm__("FUN_0806f5ac");

extern const char str_systemError[] __asm__("s_08277104");
extern const char msg_noCall[] __asm__("s_08278138");
extern const char msg_badType[] __asm__("s_08278178");
extern const char msg_respFailed[] __asm__("s_082781ac");
extern const char key_devGroupId[] __asm__("s_08276ff0");
extern const char msg_devGroupIdFailed[] __asm__("s_082781fc");
extern const char key_device[] __asm__("s_08278254");
extern const char str_parameterError[] __asm__("s_0827825c");
extern const char msg_deviceFailed[] __asm__("s_08278278");
extern const char msg_deviceTooLong[] __asm__("s_082782c8");
extern const char key_timestamp[] __asm__("s_08278300");
extern const char msg_timestampFailed[] __asm__("s_0827830c");
extern const char msg_timestampTooLong[] __asm__("s_08278360");
extern const char msg_callocFailed[] __asm__("s_0827839c");
extern const char msg_insertFailed[] __asm__("s_082783e4");
extern const char str_result[] __asm__("s_082770fc");
extern const char msg_sendFailed[] __asm__("s_08278430");

int sOA_Device_Add_SysCallCB(struct OA *m, void *call) __asm__("FUN_0806f2d4");

int sOA_Device_Add_SysCallCB(struct OA *m, void *call)
{
    int ret = 0;
    const char *resultStr = str_systemError;
    void *resp = 0;
    int *devGroupId = 0;
    char *device = 0;
    char *timestamp = 0;
    struct OA_sysCall *sc;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (*(int *)call != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetInteger(call, key_devGroupId, &devGroupId) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_devGroupIdFailed);
        } else if (GCFStruct_GetString(call, key_device, &device) != 0) {
            ret = 1;
            resultStr = str_parameterError;
            CDispatcher_SendError2Router(m->owner, msg_deviceFailed);
        } else if (StarRec_PAL_strlen(device) > 63) {
            resultStr = str_parameterError;
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deviceTooLong);
        } else if (GCFStruct_GetString(call, key_timestamp, &timestamp) != 0) {
            ret = 1;
            resultStr = str_parameterError;
            CDispatcher_SendError2Router(m->owner, msg_timestampFailed);
        } else if (StarRec_PAL_strlen(timestamp) > 19) {
            ret = 1;
            resultStr = str_parameterError;
            CDispatcher_SendError2Router(m->owner, msg_timestampTooLong);
        } else {
            sc = internStarRec_PAL_calloc(1, sizeof(*sc));
            if (sc == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_callocFailed);
            } else {
                sc->resp = resp;
                sc->m = m;
                sc->devGroupId = *devGroupId;
                StarRec_PAL_strncpy(sc->device, device, 63);
                StarRec_PAL_strncpy(sc->timestamp, timestamp, 19);
                if (GCFMsgMgr_InsertSysCall(m->gcfMsgMgr, ((int *)call)[2], sc, sOA_Device_Add_GcfMsgMgrCB) != 0) {
                    StarRec_PAL_MemFree(sc);
                    resultStr = str_systemError;
                    ret = 1;
                    CDispatcher_SendError2Router(m->owner, msg_insertFailed);
                }
            }
        }
        if (ret == 1) {
            if (ObjectAccess_Common_SysCallResp(m, resp, str_result, resultStr) != 0) {
                GCFStruct_FreeGCFStruct(resp);
                CDispatcher_SendError2Router(m->owner, msg_sendFailed);
            } else
                ret = 0;
        }
    }
    return ret;
}
