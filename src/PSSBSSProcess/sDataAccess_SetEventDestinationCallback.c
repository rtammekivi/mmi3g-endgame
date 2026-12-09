/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad004[0x38 - 0x004];
    char *eventDestination;
    char pad03c[0x60 - 0x03c];
    int type;
    char pad064[0xa0 - 0x064];
    void *eventMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int DataAccess_SendGCFResp(struct DataAccess *c, void *gcf, const char *ident, const char *value) __asm__("FUN_08065c18");

extern const char s_OK[] __asm__("s_08269988");
extern const char s_PARAMETER_ERROR[] __asm__("s_08269710");
extern const char msg_badMsg[] __asm__("s_0826bdbc");
extern const char msg_badType[] __asm__("s_0826bdf8");
extern const char msg_respFailed[] __asm__("s_0826be3c");
extern const char id_destination[] __asm__("s_08267418");
extern const char msg_destFailed[] __asm__("s_0826be8c");
extern const char msg_callocFailed[] __asm__("s_0826bee0");
extern const char msg_strcpyFailed[] __asm__("s_0826bf28");
extern const char ev_deviceData[] __asm__("s_0826bf70");
extern const char ev_phonebookEntry[] __asm__("s_0826bf8c");
extern const char msg_deregFailed[] __asm__("s_0826bfac");
extern const char msg_regFailed[] __asm__("s_0826c02c");
extern const char str_result[] __asm__("s_082683e4");
extern const char msg_sendFailed[] __asm__("s_0826c0ac");

int sDataAccess_SetEventDestinationCallback(struct DataAccess *m, int *call) __asm__("FUN_080675fc");

int sDataAccess_SetEventDestinationCallback(struct DataAccess *m, int *call)
{
    int ret = 0;
    struct DataAccess *da;
    const char *result = s_OK;
    const char *dest = 0;
    void *resp = 0;

    if (m == 0)
        ret = 1;
    else {
        da = m;
        if (call == 0) {
            CDispatcher_SendError2Router(m->owner, msg_badMsg);
            ret = 1;
        } else if (call[0] != 1) {
            CDispatcher_SendError2Router(m->owner, msg_badType);
            ret = 1;
        } else {
            if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
                CDispatcher_SendError2Router(da->owner, msg_respFailed);
                ret = 1;
            } else if (GCFStruct_GetString(call, id_destination, &dest) != 0) {
                CDispatcher_SendError2Router(da->owner, msg_destFailed);
                result = s_PARAMETER_ERROR;
            } else {
                internStarRec_PAL_free(da->eventDestination);
                da->eventDestination = 0;
                if (*dest != 0) {
                    da->eventDestination = internStarRec_PAL_calloc(StarRec_PAL_strlen(dest) + 1, 1);
                    if (da->eventDestination == 0) {
                        CDispatcher_SendError2Router(da->owner, msg_callocFailed);
                        ret = 1;
                    } else if (StarRec_PAL_strcpy(da->eventDestination, dest) == 0) {
                        CDispatcher_SendError2Router(da->owner, msg_strcpyFailed);
                        ret = 1;
                    } else {
                        if (da->type == 1) {
                            if (EventMgr_DeRegisterEvent(da->eventMgr, ev_deviceData, dest) != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(da->owner, msg_deregFailed);
                            } else if (EventMgr_RegisterEvent(da->eventMgr, ev_deviceData, dest) != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(da->owner, msg_regFailed);
                            }
                        } else {
                            if (EventMgr_DeRegisterEvent(da->eventMgr, ev_phonebookEntry, dest) != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(da->owner, msg_deregFailed);
                            } else if (EventMgr_RegisterEvent(da->eventMgr, ev_phonebookEntry, dest) != 0) {
                                ret = 1;
                                CDispatcher_SendError2Router(da->owner, msg_regFailed);
                            }
                        }
                    }
                }
            }
            if (ret == 0) {
                if (DataAccess_SendGCFResp(da, resp, str_result, result) != 0) {
                    CDispatcher_SendError2Router(da->owner, msg_sendFailed);
                    GCFStruct_FreeGCFStruct(resp);
                    internStarRec_PAL_free(da->eventDestination);
                    da->eventDestination = 0;
                    ret = 1;
                }
            } else {
                if (da->eventDestination != 0) {
                    internStarRec_PAL_free(da->eventDestination);
                    da->eventDestination = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            }
        }
    }
    return ret;
}
