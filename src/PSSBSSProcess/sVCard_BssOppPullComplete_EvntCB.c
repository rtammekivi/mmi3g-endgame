/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0xd8 - 0x04];
    int serverPull;
};

extern const char msg_noEvnt[] __asm__("s_082491f8");
extern const char msg_type[] __asm__("s_08249240");
extern const char key_status[] __asm__("s_0824927c");
extern const char msg_status[] __asm__("s_08249284");
extern const char key_handle[] __asm__("s_08248880");
extern const char msg_handle[] __asm__("s_08248888");
extern const char msg_statusId[] __asm__("s_082492cc");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int BssOppPullcompleteStatus_fromStr(const char *s, int *out) __asm__("FUN_0804fe98");
int VCard_OppPullComplete_Event(struct VCard *vc, int status) __asm__("FUN_0804effc");
int sVCard_Action_PullComplete(struct VCard *vc, int handle, int status) __asm__("FUN_0804d42c");

int sVCard_BssOppPullComplete_EvntCB(struct VCard *vc, int *ev) __asm__("FUN_08050cbc");

int sVCard_BssOppPullComplete_EvntCB(struct VCard *vc, int *ev)
{
    int ret = 0;
    const char *status = 0;
    int *handle = 0;
    int statusId = 0;

    if (vc == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_noEvnt);
    } else if (ev[0] != 4) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_type);
    } else if (GCFStruct_GetIdentifier(ev, key_status, &status) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_status);
    } else if (GCFStruct_GetInteger(ev, key_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_handle);
    } else if (BssOppPullcompleteStatus_fromStr(status, &statusId) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_statusId);
    } else if (vc->serverPull != 0)
        VCard_OppPullComplete_Event(vc, statusId);
    else
        sVCard_Action_PullComplete(vc, *handle, statusId);
    return ret;
}
