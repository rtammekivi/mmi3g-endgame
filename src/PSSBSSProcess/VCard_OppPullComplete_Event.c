/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[88 - 0x04];
    char dest[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **gcf) __asm__("FUN_08048ab8");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int BssOppPullcompleteStatus_toStr(int v, const char **out) __asm__("FUN_0804feb4");

extern const char str_event[] __asm__("s_08245b14");
extern const char msg_createFailed[] __asm__("s_08245b30");
extern const char msg_statusFailed[] __asm__("s_08245b70");
extern const char key_status[] __asm__("s_08245968");
extern const char msg_appendFailed[] __asm__("s_08245bc4");
extern const char msg_sendFailed[] __asm__("s_08245c20");

int VCard_OppPullComplete_Event(struct VCard *vc, int status) __asm__("FUN_0804effc");

int VCard_OppPullComplete_Event(struct VCard *vc, int status)
{
    int ret = 0;
    void *ev = 0;
    const char *str = 0;

    if (vc == 0)
        ret = 1;
    else if (GCFStruct_CreateEvnt(vc->dest, str_event, &ev) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_createFailed);
    } else if (BssOppPullcompleteStatus_toStr(status, &str) == 1) {
        ret = 1;
        GCFStruct_FreeGCFStruct(ev);
        CDispatcher_SendError2Router(vc->owner, msg_statusFailed);
    } else if (GCFStruct_AppendIdentFV(ev, key_status, str) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(ev);
        CDispatcher_SendError2Router(vc->owner, msg_appendFailed);
    } else if (CDispatcher_SendGCFStruct2Router(vc->owner, ev) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(ev);
        CDispatcher_SendError2Router(vc->owner, msg_sendFailed);
    }
    return ret;
}
