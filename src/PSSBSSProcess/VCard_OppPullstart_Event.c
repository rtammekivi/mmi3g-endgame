/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x58 - 0x04];
    char evntDest[1];
};

extern const char msg_badName[] __asm__("s_08245744");
extern const char str_evnt[] __asm__("s_0824577c");
extern const char msg_create[] __asm__("s_08245794");
extern const char key_name[] __asm__("s_082457e0");
extern const char msg_appendName[] __asm__("s_082457e8");
extern const char key_length[] __asm__("s_08245838");
extern const char msg_appendLength[] __asm__("s_08245840");
extern const char key_handle[] __asm__("s_08244ab0");
extern const char msg_appendHandle[] __asm__("s_08245890");
extern const char msg_send[] __asm__("s_082458d4");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");

int VCard_OppPullstart_Event(struct VCard *vc, const char *name, int length, int handle) __asm__("FUN_0804ed8c");

int VCard_OppPullstart_Event(struct VCard *vc, const char *name, int length, int handle)
{
    int ret = 0;
    void *evnt = 0;

    if (vc == 0)
        ret = 1;
    else if (name == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_badName);
    } else if (GCFStruct_CreateEvnt(vc->evntDest, str_evnt, &evnt) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_create);
    } else if (GCFStruct_AppendStringFV(evnt, key_name, name) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(evnt);
        CDispatcher_SendError2Router(vc->owner, msg_appendName);
    } else if (GCFStruct_AppendIntFV(evnt, key_length, length) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(evnt);
        CDispatcher_SendError2Router(vc->owner, msg_appendLength);
    } else if (GCFStruct_AppendIntFV(evnt, key_handle, handle) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(evnt);
        CDispatcher_SendError2Router(vc->owner, msg_appendHandle);
    } else if (CDispatcher_SendGCFStruct2Router(vc->owner, evnt) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(evnt);
        CDispatcher_SendError2Router(vc->owner, msg_send);
    }
    return ret;
}
