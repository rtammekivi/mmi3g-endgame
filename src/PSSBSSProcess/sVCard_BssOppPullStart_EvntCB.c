/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0xd8 - 0x04];
    int serverPull;
    char paddc[0xf0 - 0xdc];
    unsigned int flags;
};

extern const char msg_noEvnt[] __asm__("s_08248744");
extern const char msg_type[] __asm__("s_0824878c");
extern const char key_name[] __asm__("s_082487c4");
extern const char msg_name[] __asm__("s_082487cc");
extern const char key_length[] __asm__("s_08248820");
extern const char msg_length[] __asm__("s_08248828");
extern const char key_handle[] __asm__("s_08248880");
extern const char msg_handle[] __asm__("s_08248888");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int VCard_OppPullstart_Event(struct VCard *vc, const char *name, int length, int handle) __asm__("FUN_0804ed8c");
int sVCard_Action_PullStart(struct VCard *vc, const char *name, int length) __asm__("FUN_0804d518");

int sVCard_BssOppPullStart_EvntCB(struct VCard *vc, int *ev) __asm__("FUN_08050658");

int sVCard_BssOppPullStart_EvntCB(struct VCard *vc, int *ev)
{
    int ret = 0;
    const char *name = 0;
    int *length = 0;
    int *handle = 0;

    if (vc == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_noEvnt);
    } else if (ev[0] != 4) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_type);
    } else if (GCFStruct_GetString(ev, key_name, &name) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_name);
    } else if (GCFStruct_GetInteger(ev, key_length, &length) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_length);
    } else if (GCFStruct_GetInteger(ev, key_handle, &handle) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_handle);
    } else {
        vc->flags |= 8;
        if (vc->serverPull != 0)
            VCard_OppPullstart_Event(vc, name, *length, *handle);
        else
            sVCard_Action_PullStart(vc, name, *length);
    }
    return ret;
}
