/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhone {
    void *owner;
    char pad04[0xf90 - 0x04];
    void *eventMgr;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int EventMgr_DeRegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_08047e40");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int sPhone_RegisterPhonebookCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08125d84");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char id_result[] __asm__("s_08318674");
extern const char id_name[] __asm__("s_0831dcd4");
extern const char ev_simState[] __asm__("s_083176dc");
extern const char ev_phonebookEntry[] __asm__("s_0831dd2c");
extern const char msg_rpInvalid[] __asm__("s_0831dc14");
extern const char msg_rpType[] __asm__("s_0831dc4c");
extern const char msg_rpRespHeader[] __asm__("s_0831dc88");
extern const char msg_rpGetString[] __asm__("s_0831dcdc");
extern const char msg_rpDeRegister[] __asm__("s_0831dd48");
extern const char msg_rpRegister[] __asm__("s_0831dd90");
extern const char msg_rpResp[] __asm__("s_0831ddd8");

int sPhone_RegisterPhonebookCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    const char *result = res_ok;
    const char *name = 0;
    void *resp = 0;
    struct sPhone *p;
    int rc;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_rpInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_rpType);
            err = 1;
        } else {
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rpRespHeader);
                err = 1;
            } else if (GCFStruct_GetString(msg, id_name, &name) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rpGetString);
                result = res_paramError;
            } else if (rc = EventMgr_DeRegisterEvent(p->eventMgr, ev_simState, name), rc != 0 && rc != 3 && rc != 4) {
                CDispatcher_SendError2Router(p->owner, msg_rpDeRegister);
                err = 1;
            } else if (rc = EventMgr_DeRegisterEvent(p->eventMgr, ev_phonebookEntry, name), rc != 0 && rc != 3 && rc != 4) {
                CDispatcher_SendError2Router(p->owner, msg_rpDeRegister);
                err = 1;
            } else if (EventMgr_RegisterEvent(p->eventMgr, ev_simState, name) != 0
                       || EventMgr_RegisterEvent(p->eventMgr, ev_phonebookEntry, name) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rpRegister);
                err = 1;
            }
            if (err == 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_rpResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            } else if (resp != 0)
                GCFStruct_FreeGCFStruct(resp);
        }
    }
    return err;
}
