/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sSimService {
    void *owner;
    char pad04[0x74];
    char *evDest;
    char pad7c[0x684];
    void *eventMgr;
};

int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int sSimService_SendGCFResp(struct sSimService *s, void *resp, const char *name, const char *value) __asm__("FUN_08154c9c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char str_resultOk[] __asm__("s_0834db38");
extern const char msg_invalidMsg[] __asm__("s_0834dcdc");
extern const char msg_invalidType[] __asm__("s_0834dd0c");
extern const char msg_createFailed[] __asm__("s_0834dd44");
extern const char id_destination[] __asm__("s_0834dd88");
extern const char msg_getStringFailed[] __asm__("s_0834dd94");
extern const char str_resultParamError[] __asm__("s_0834dddc");
extern const char msg_callocFailed[] __asm__("s_0834de00");
extern const char msg_strcpyFailed[] __asm__("s_0834de3c");
extern const char id_result[] __asm__("s_0834dc90");
extern const char msg_sendRespFailed[] __asm__("s_0834de78");
extern const char *const simServiceEvents[] __asm__("d_083a0907+69821");

int sSimService_SetEvDstCallbck(struct sSimService *handle, struct GcfMsg *msg) __asm__("FUN_08155158");

int sSimService_SetEvDstCallbck(struct sSimService *handle, struct GcfMsg *msg)
{
    struct sSimService *s;
    int ok = 0;
    void *resp;
    const char *dest = 0;
    const char *result = str_resultOk;
    const char *const *ev;
    int rc;

    resp = 0;

    if (handle == 0)
        ok = 1;
    else if (s = handle, msg == 0) {
        CDispatcher_SendError2Router(s->owner, msg_invalidMsg);
        ok = 1;
    } else if (msg->type != 1) {
        CDispatcher_SendError2Router(s->owner, msg_invalidType);
        ok = 1;
    } else {
        if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_createFailed);
            ok = 1;
        } else if (GCFStruct_GetString(msg, id_destination, &dest) != 0) {
            CDispatcher_SendError2Router(s->owner, msg_getStringFailed);
            result = str_resultParamError;
        } else {
            if (s->evDest != 0) {
                for (ev = simServiceEvents; *ev != 0 && ok == 0; ev++) {
                    rc = EventMgr_DeRegisterEvent(s->eventMgr, *ev, s->evDest);
                    if (rc != 0 && rc != 3 && rc != 4) {
                        ok = 1;
                        CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                    }
                }
            }
            if (dest[0] != 0) {
                for (ev = simServiceEvents; *ev != 0 && ok == 0; ev++) {
                    if (EventMgr_RegisterEvent(s->eventMgr, *ev, dest) != 0) {
                        ok = 1;
                        CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                    }
                }
            }
            internStarRec_PAL_free(s->evDest);
            s->evDest = 0;
            if (dest[0] != 0) {
                s->evDest = internStarRec_PAL_calloc(StarRec_PAL_strlen(dest) + 1, 1);
                if (s->evDest == 0) {
                    CDispatcher_SendError2Router(s->owner, msg_callocFailed);
                    ok = 1;
                } else if (StarRec_PAL_strcpy(s->evDest, dest) == 0) {
                    CDispatcher_SendError2Router(s->owner, msg_strcpyFailed);
                    ok = 1;
                }
            }
        }
        if (ok == 0) {
            if (sSimService_SendGCFResp(s, resp, id_result, result) != 0) {
                CDispatcher_SendError2Router(s->owner, msg_sendRespFailed);
                GCFStruct_FreeGCFStruct(resp);
                internStarRec_PAL_free(s->evDest);
                s->evDest = 0;
                ok = 1;
            }
        } else {
            if (s->evDest != 0) {
                internStarRec_PAL_free(s->evDest);
                s->evDest = 0;
            }
            if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return ok;
}
