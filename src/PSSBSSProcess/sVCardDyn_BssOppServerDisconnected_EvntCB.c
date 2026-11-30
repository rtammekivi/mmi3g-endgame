/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[40 - 0x04];
    unsigned int flags;
    char padf[44 - 40 - 4];
    char service[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int VCard_ServiceDisconnect_Event(struct VCard *vc, void *service) __asm__("FUN_0809f150");

extern const char msg_noEvnt[] __asm__("s_082bf43c");
extern const char msg_type[] __asm__("s_082bf490");
extern const char msg_notNeeded[] __asm__("s_082bf528");
extern const char key_handle[] __asm__("s_082bdb1c");
extern const char msg_handle[] __asm__("s_082bf4d4");

int sVCardDyn_BssOppServerDisconnected_EvntCB(struct VCard *vc, int *ev) __asm__("FUN_080a1ef8");

int sVCardDyn_BssOppServerDisconnected_EvntCB(struct VCard *vc, int *ev)
{
    int ret = 0;
    int *handle = 0;

    if (vc == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_noEvnt);
    } else if (ev[0] != 4) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_type);
    } else if (GCFStruct_GetInteger(ev, key_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_handle);
    } else {
        vc->flags |= 0x1000;
        if ((vc->flags & 0x2800) == 0)
            VCard_ServiceDisconnect_Event(vc, vc->service);
        else
            CDispatcher_SendInfo2Router(vc->owner, msg_notNeeded);
    }
    return ret;
}
