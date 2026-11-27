/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DDInst {
    void *owner;
};

struct DDEvent {
    struct DDInst *inst;
    int service;
    int useridRequired;
    const char *realm;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int Protocol_toStr(int v, const char **out) __asm__("FUN_08089d14");

extern const char msg_service_failed[] __asm__("s_08297e54");
extern const char key_service[] __asm__("s_08292948");
extern const char msg_append_service_failed[] __asm__("s_08297eb8");
extern const char str_true[] __asm__("s_08297f24");
extern const char str_false[] __asm__("s_08297f2c");
extern const char key_userid_required[] __asm__("s_08297f34");
extern const char msg_append_userid_failed[] __asm__("s_08297f44");
extern const char key_realm[] __asm__("s_08297fb8");
extern const char msg_append_realm_failed[] __asm__("s_08297fc0");

int sDD_AuthenticationRequired_eventDataComposeFunc(void *pEvntGCFStruct, void *pData) __asm__("FUN_08089720");

int sDD_AuthenticationRequired_eventDataComposeFunc(void *pEvntGCFStruct, void *pData)
{
    struct DDEvent *pEvent = pData;
    int ret = 0;
    const char *str = 0;

    if (pEvntGCFStruct == 0)
        ret = 2;
    else if (pEvent == 0)
        ret = 2;
    else if (pEvent->inst == 0)
        ret = 2;
    else if (Protocol_toStr(pEvent->service, &str) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_service_failed);
    } else if (GCFStruct_AppendIdentFV(pEvntGCFStruct, key_service, str) != 0)
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_service_failed);
    else if (GCFStruct_AppendIdentFV(pEvntGCFStruct, key_userid_required,
                                     pEvent->useridRequired != 0 ? str_true : str_false) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_userid_failed);
    } else if (GCFStruct_AppendStringFV(pEvntGCFStruct, key_realm, pEvent->realm) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(pEvent->inst->owner, msg_append_realm_failed);
    }
    return ret;
}
