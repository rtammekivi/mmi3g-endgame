/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0xdc - 0x04];
    char service[0xf0 - 0xdc];
    unsigned int flags;
    char padf4[0x104 - 0xf4];
    int disconnected;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetIdentifier(void *gcf, const char *ident, const char **out) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int VCard_ServiceDisconnect_Event(struct VCard *vc, const char *address) __asm__("FUN_0804f0cc");

extern const char msg_noEvnt[] __asm__("s_082497c8");
extern const char msg_type[] __asm__("s_08249810");
extern const char key_reason[] __asm__("s_0824984c");
extern const char msg_reason[] __asm__("s_08249854");
extern const char key_handle[] __asm__("s_08248880");
extern const char msg_handle[] __asm__("s_082498a4");

int sVCard_BssOppDisconnected_EvntCB(struct VCard *vc, int *ev) __asm__("FUN_08050ff8");

int sVCard_BssOppDisconnected_EvntCB(struct VCard *vc, int *ev)
{
    int ret = 0;
    const char *reason = 0;
    int *handle = 0;

    if (vc == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_noEvnt);
    } else if (ev[0] != 4) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_type);
    } else if (GCFStruct_GetIdentifier(ev, key_reason, &reason) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_reason);
    } else if (GCFStruct_GetInteger(ev, key_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_handle);
    } else if (!(vc->flags & 8)) {
        VCard_ServiceDisconnect_Event(vc, vc->service);
        vc->disconnected = 1;
    }
    return ret;
}
