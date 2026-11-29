/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MediaPlayer {
    void *owner;
    char pad4[0x14 - 4];
    void *eventMgr;
    char pad18[0x18c - 0x18];
    char eventDest[128];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_FreeGCFStruct(void *resp) __asm__("FUN_08047c2c");
int GCFStruct_GetString(void *req, const char *key, const char **value) __asm__("FUN_08048268");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int MediaPlayer_Common_SysCallResp(struct MediaPlayer *m, void *resp, const char *name, const char *value) __asm__("FUN_081fd524");

extern const char str_parameterError[] __asm__("s_0838bdc0");
extern const char str_systemError[] __asm__("s_0838bfdc");
extern const char str_result[] __asm__("s_0838c17c");
extern const char msg_noCall[] __asm__("s_0838cd94");
extern const char msg_badType[] __asm__("s_0838cde0");
extern const char msg_respFailed[] __asm__("s_0838ce20");
extern const char str_destination[] __asm__("s_0838ce7c");
extern const char msg_getString[] __asm__("s_0838ce88");
extern const char msg_badLength[] __asm__("s_0838cee8");
extern const char str_evConnState[] __asm__("s_0838cf40");
extern const char msg_deregConnState[] __asm__("s_0838cf60");
extern const char msg_regConnState[] __asm__("s_0838cfe4");
extern const char str_evMediaState[] __asm__("s_0838d064");
extern const char msg_deregMediaState[] __asm__("s_0838d080");
extern const char msg_regMediaState[] __asm__("s_0838d0fc");
extern const char str_evCommand[] __asm__("s_0838d178");
extern const char msg_deregCommand[] __asm__("s_0838d18c");
extern const char msg_regCommand[] __asm__("s_0838d200");
extern const char str_resultOk[] __asm__("s_0838d274");
extern const char str_evTrackChanged[] __asm__("s_0838d720");
extern const char str_evPosChanged[] __asm__("s_0838d91c");
extern const char str_evBattStatus[] __asm__("s_0838ba08");
extern const char msg_sendFailed[] __asm__("s_0838d284");

int sMediaPlayer_SetEventDest_SysCallCB(struct MediaPlayer *m, int *call) __asm__("FUN_081fdef8");

static int sMediaPlayer_RegisterFanOut(struct MediaPlayer *m, const char *ev, const char *dest)
{
    if (EventMgr_DeRegisterEvent(m->eventMgr, ev, dest) != 0 || EventMgr_RegisterEvent(m->eventMgr, ev, dest) != 0) {
        CDispatcher_SendError2Router(m->owner, "sMediaPlayer_SetEventDest_SysCallCB(), event registration failed.");
        return 1;
    }
    return 0;
}

int sMediaPlayer_SetEventDest_SysCallCB(struct MediaPlayer *m, int *call)
{
    int ret = 0;
    const char *result = str_systemError;
    void *resp = 0;
    const char *dest = 0;

    if (m == 0)
        ret = 1;
    else if (call == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noCall);
    } else if (*call != 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (GCFStruct_CreateRespHeader(call, &resp) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_respFailed);
    } else {
        if (GCFStruct_GetString(call, str_destination, &dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_getString);
        } else if (StarRec_PAL_strlen(dest) == 0) {
            ret = 1;
            result = str_parameterError;
            CDispatcher_SendError2Router(m->owner, msg_badLength);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evConnState, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregConnState);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evConnState, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regConnState);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evMediaState, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregMediaState);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evMediaState, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regMediaState);
        } else if (EventMgr_DeRegisterEvent(m->eventMgr, str_evCommand, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_deregCommand);
        } else if (EventMgr_RegisterEvent(m->eventMgr, str_evCommand, dest) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_regCommand);
        } else if (sMediaPlayer_RegisterFanOut(m, str_evTrackChanged, dest) != 0 ||
                   sMediaPlayer_RegisterFanOut(m, str_evPosChanged, dest) != 0 ||
                   sMediaPlayer_RegisterFanOut(m, str_evBattStatus, dest) != 0) {
            ret = 1;
        } else {
            result = str_resultOk;
            if (StarRec_PAL_strcmp(dest, "IOFSMediaBT") != 0) {
                StarRec_PAL_memset(m->eventDest, 0, sizeof(m->eventDest));
                StarRec_PAL_strncpy(m->eventDest, dest, sizeof(m->eventDest) - 1);
            }
        }
        if (MediaPlayer_Common_SysCallResp(m, resp, str_result, result) != 0) {
            ret = 1;
            GCFStruct_FreeGCFStruct(resp);
            CDispatcher_SendError2Router(m->owner, msg_sendFailed);
        }
    }
    return ret;
}
