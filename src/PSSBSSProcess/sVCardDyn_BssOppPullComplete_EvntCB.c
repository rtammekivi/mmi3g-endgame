/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[40 - 0x04];
    unsigned int flags;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int BssOppPullcompleteStatus_fromStr(const char *s, int *out) __asm__("FUN_080a07d8");
int VCardDyn_OppPullComplete_Event(struct VCard *vc, int status) __asm__("FUN_0809f080");

extern const char msg_noEvnt[] __asm__("s_082be854");
extern const char msg_type[] __asm__("s_082be8a0");
extern const char key_status[] __asm__("s_082be8e0");
extern const char msg_status[] __asm__("s_082be8e8");
extern const char key_handle[] __asm__("s_082bdb1c");
extern const char msg_handle[] __asm__("s_082be934");
extern const char msg_statusId[] __asm__("s_082be990");

int sVCardDyn_BssOppPullComplete_EvntCB(struct VCard *vc, int *ev) __asm__("FUN_080a18b0");

int sVCardDyn_BssOppPullComplete_EvntCB(struct VCard *vc, int *ev)
{
    int ret = 0;
    const char *statusStr = 0;
    int *handle = 0;
    int status = 0;

    if (vc == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_noEvnt);
    } else if (ev[0] != 4) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_type);
    } else if (GCFStruct_GetIdentifier(ev, key_status, &statusStr) != 0)
        CDispatcher_SendError2Router(vc->owner, msg_status);
    else if (GCFStruct_GetInteger(ev, key_handle, &handle) != 0)
        CDispatcher_SendError2Router(vc->owner, msg_handle);
    else if (BssOppPullcompleteStatus_fromStr(statusStr, &status) == 1)
        CDispatcher_SendError2Router(vc->owner, msg_statusId);
    else {
        vc->flags |= 0x40;
        if (status == 0)
            vc->flags |= 0x10;
        VCardDyn_OppPullComplete_Event(vc, status);
    }
    return ret;
}
