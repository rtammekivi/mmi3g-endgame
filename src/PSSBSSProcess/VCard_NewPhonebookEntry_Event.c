/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x98 - 0x04];
    char eventDest[0xdc - 0x98];
    char address[1];
};

struct VCard_pbEntry {
    int index;
    char name[256];
    char number[64];
    char category[64];
    int numberType;
    char sound[256];
    char class_[64];
    int status;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_CreateEvnt(const char *dest, const char *name, void **evt) __asm__("FUN_08048ab8");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int EvStatus_toStr(int v, const char **out) __asm__("FUN_0804feec");

extern const char msg_noEntry[] __asm__("s_08245e98");
extern const char str_event[] __asm__("s_08245ed8");
extern const char msg_create[] __asm__("s_08245ef4");
extern const char msg_statusStr[] __asm__("s_08245f44");
extern const char id_status[] __asm__("s_08245968");
extern const char msg_status[] __asm__("s_08245f8c");
extern const char id_index[] __asm__("s_08245fe4");
extern const char msg_index[] __asm__("s_08245fec");
extern const char id_name[] __asm__("s_082457e0");
extern const char msg_name[] __asm__("s_08246040");
extern const char id_number[] __asm__("s_08246098");
extern const char msg_number[] __asm__("s_082460a0");
extern const char id_category[] __asm__("s_082460f8");
extern const char msg_category[] __asm__("s_08246104");
extern const char id_numberType[] __asm__("s_08246160");
extern const char msg_numberType[] __asm__("s_0824616c");
extern const char id_sound[] __asm__("s_082461c8");
extern const char msg_sound[] __asm__("s_082461d0");
extern const char id_class[] __asm__("s_08246228");
extern const char msg_class[] __asm__("s_08246230");
extern const char id_address[] __asm__("s_0824508c");
extern const char msg_address[] __asm__("s_08246288");
extern const char msg_send[] __asm__("s_082462e4");

int VCard_NewPhonebookEntry_Event(struct VCard *vc, struct VCard_pbEntry *entry) __asm__("FUN_0804f188");

int VCard_NewPhonebookEntry_Event(struct VCard *vc, struct VCard_pbEntry *entry)
{
    int ret = 0;
    void *gcf = 0;
    const char *status = 0;

    if (vc == 0)
        ret = 1;
    else if (entry == 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_noEntry);
    } else if (GCFStruct_CreateEvnt(vc->eventDest, str_event, &gcf) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(vc->owner, msg_create);
    } else if (EvStatus_toStr(entry->status, &status) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_statusStr);
    } else if (GCFStruct_AppendIdentFV(gcf, id_status, status) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_status);
    } else if (GCFStruct_AppendIntFV(gcf, id_index, entry->index) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_index);
    } else if (GCFStruct_AppendStringFV(gcf, id_name, entry->name) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_name);
    } else if (GCFStruct_AppendStringFV(gcf, id_number, entry->number) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_number);
    } else if (GCFStruct_AppendIdentFV(gcf, id_category, entry->category) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_category);
    } else if (GCFStruct_AppendIntFV(gcf, id_numberType, entry->numberType) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_numberType);
    } else if (GCFStruct_AppendStringFV(gcf, id_sound, entry->sound) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_sound);
    } else if (GCFStruct_AppendIdentFV(gcf, id_class, entry->class_) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_class);
    } else if (GCFStruct_AppendStringFV(gcf, id_address, vc->address) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_address);
    } else if (CDispatcher_SendGCFStruct2Router(vc->owner, gcf) != 0) {
        ret = 1;
        GCFStruct_FreeGCFStruct(gcf);
        CDispatcher_SendError2Router(vc->owner, msg_send);
    }
    return ret;
}
