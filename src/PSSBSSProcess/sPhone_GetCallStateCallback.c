/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhoneCall {
    int state;
    char pad04[0x16c - 0x04];
};

struct sPhone {
    void *owner;
    char pad04[0xe0 - 0x04];
    int notOpen;
    char pade4[0xec - 0xe4];
    struct sPhoneCall call[8];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_GetCallStateCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081242b8");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char st_idle[] __asm__("s_083188c8");
extern const char st_dialling[] __asm__("s_083188e0");
extern const char st_alerting[] __asm__("s_083188fc");
extern const char st_ringing[] __asm__("s_08318918");
extern const char st_active[] __asm__("s_08318930");
extern const char st_onHold[] __asm__("s_08318948");
extern const char st_waiting[] __asm__("s_08318960");
extern const char msg_gcInvalid[] __asm__("s_0831bbec");
extern const char msg_gcType[] __asm__("s_0831bc1c");
extern const char msg_gcRespHeader[] __asm__("s_0831bc54");
extern const char id_callId[] __asm__("s_08318e60");
extern const char msg_gcCallId[] __asm__("s_0831bc98");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_gcNotOpen[] __asm__("s_0831bce0");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_csParam[] __asm__("s_0831bd14");
extern const char id_callState[] __asm__("s_0831bd48");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_csAppend[] __asm__("s_0831bd54");
extern const char msg_csSend[] __asm__("s_0831bd98");
extern const char msg_gcResp[] __asm__("s_0831bde4");

static int sPhone_SendGetCallStateResp(struct sPhone *p, void *gcf, const char *state, const char *result)
{
    int err = 0;

    if (p == 0)
        err = 1;
    else if (gcf == 0 || result == 0) {
        CDispatcher_SendError2Router(p->owner, msg_csParam);
        err = 1;
    } else if (GCFStruct_AppendIdentFV(gcf, id_callState, state) != 0
               || GCFStruct_AppendIdentFV(gcf, id_result, result) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_csAppend);
        err = 1;
    } else if (CDispatcher_SendGCFStruct2Router(p->owner, gcf) != 0) {
        CDispatcher_SendError2Router(p->owner, msg_csSend);
        err = 1;
    }
    return err;
}

int sPhone_GetCallStateCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    const char *state = st_idle;
    const char *result = res_ok;
    void *resp = 0;
    int *callId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_gcInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_gcType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                err = 1;
                CDispatcher_SendError2Router(p->owner, msg_gcRespHeader);
            } else if (GCFStruct_GetInteger(msg, id_callId, &callId) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_gcCallId);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_gcNotOpen);
                result = res_notOpen;
            } else
                switch (p->call[*callId - 1].state) {
                case 0: state = st_idle; break;
                case 1: state = st_dialling; break;
                case 2: state = st_dialling; break;
                case 3: state = st_alerting; break;
                case 4: state = st_ringing; break;
                case 5: state = st_active; break;
                case 6: state = st_onHold; break;
                case 7: state = st_waiting; break;
                }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (sPhone_SendGetCallStateResp(p, resp, state, result) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_gcResp);
                GCFStruct_FreeGCFStruct(resp);
                err = 1;
            }
        }
    }
    return err;
}
