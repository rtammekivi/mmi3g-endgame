/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **gcf) __asm__("FUN_08048ab8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

extern const char msg_badAddress[] __asm__("s_082b9d4c");
extern const char str_dataCtrl[] __asm__("s_082b9d8c");
extern const char str_event[] __asm__("s_082b9d98");
extern const char msg_createFailed[] __asm__("s_082b9db4");
extern const char key_address[] __asm__("s_082b92ac");
extern const char msg_appendFailed[] __asm__("s_082b9df4");
extern const char msg_sendFailed[] __asm__("s_082b9e40");

int VCardDyn_ServiceDisconnect_Event(struct VCard *vc, const char *address) __asm__("FUN_0809f150");

int VCardDyn_ServiceDisconnect_Event(struct VCard *vc, const char *address)
{
    int ret = 0;
    void *ev = 0;

    if (vc == 0)
        ret = 1;
    else if (address == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_badAddress);
    } else if (GCFStruct_CreateEvnt(str_dataCtrl, str_event, &ev) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_createFailed);
    } else if (GCFStruct_AppendStringFV(ev, key_address, address) != 0) {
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
