/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct VCard {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
    char pad10[0xd8 - 0x10];
    int handover;
};

struct VCard_pbEntry {
    struct VCard *m;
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
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
int EvStatus_fromStr(const char *s, int *out) __asm__("FUN_0804fed0");
void VCard_GcfMsgMgr_Event_RecvPhoneBookEntryCB(void *pCtx, int cmd) __asm__("FUN_0804d33c");

extern const char msg_noEvnt[] __asm__("s_0824931c");
extern const char msg_noHandover[] __asm__("s_08249364");
extern const char id_status[] __asm__("s_0824927c");
extern const char msg_status[] __asm__("s_0824940c");
extern const char msg_statusId[] __asm__("s_08249460");
extern const char id_category[] __asm__("s_082494b0");
extern const char msg_category[] __asm__("s_082494bc");
extern const char id_index[] __asm__("s_08249518");
extern const char msg_index[] __asm__("s_08249520");
extern const char id_name[] __asm__("s_082487c4");
extern const char msg_name[] __asm__("s_08249574");
extern const char id_number[] __asm__("s_082495c8");
extern const char msg_number[] __asm__("s_082495d0");
extern const char id_numberType[] __asm__("s_08249620");
extern const char msg_numberType[] __asm__("s_0824962c");
extern const char id_sound[] __asm__("s_08249680");
extern const char msg_sound[] __asm__("s_08249688");
extern const char id_class[] __asm__("s_082496dc");
extern const char msg_class[] __asm__("s_082496e4");
extern const char msg_malloc[] __asm__("s_08249738");
extern const char msg_insert[] __asm__("s_08249778");

int sVCard_DAPhonebookEntry_EvntCB(struct VCard *m, void *ev) __asm__("FUN_08050da8");

int sVCard_DAPhonebookEntry_EvntCB(struct VCard *m, void *ev)
{
    int ret = 0;
    const char *statusStr;
    int status;
    const char *category;
    int *index;
    const char *name;
    const char *number;
    int *numberType;
    const char *sound;
    const char *class_;
    struct VCard_pbEntry *e;

    name = 0;
    number = 0;
    statusStr = 0;
    category = 0;
    index = 0;
    numberType = 0;
    sound = 0;
    class_ = 0;
    status = 2;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (m->handover == 0)
        CDispatcher_SendInfo2Router(m->owner, msg_noHandover);
    else if (GCFStruct_GetIdentifier(ev, id_status, &statusStr) != 0)
        CDispatcher_SendError2Router(m->owner, msg_status);
    else if (EvStatus_fromStr(statusStr, &status) == 1)
        CDispatcher_SendError2Router(m->owner, msg_statusId);
    else if (GCFStruct_GetIdentifier(ev, id_category, &category) != 0)
        CDispatcher_SendError2Router(m->owner, msg_category);
    else if (GCFStruct_GetInteger(ev, id_index, &index) != 0)
        CDispatcher_SendError2Router(m->owner, msg_index);
    else if (GCFStruct_GetString(ev, id_name, &name) != 0)
        CDispatcher_SendError2Router(m->owner, msg_name);
    else if (GCFStruct_GetString(ev, id_number, &number) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_number);
    } else if (GCFStruct_GetInteger(ev, id_numberType, &numberType) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_numberType);
    } else if (GCFStruct_GetString(ev, id_sound, &sound) != 0)
        CDispatcher_SendError2Router(m->owner, msg_sound);
    else if (GCFStruct_GetIdentifier(ev, id_class, &class_) != 0)
        CDispatcher_SendError2Router(m->owner, msg_class);
    else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0)
        CDispatcher_SendError2Router(m->owner, msg_malloc);
    else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        e->m = m;
        StarRec_PAL_strncpy(e->category, category, 63);
        StarRec_PAL_strncpy(e->name, name, 255);
        StarRec_PAL_strncpy(e->number, number, 63);
        StarRec_PAL_strncpy(e->class_, class_, 63);
        StarRec_PAL_strncpy(e->sound, sound, 255);
        e->index = *index;
        e->numberType = *numberType;
        e->status = status;
        if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, e, VCard_GcfMsgMgr_Event_RecvPhoneBookEntryCB) != 0) {
            internStarRec_PAL_free(e);
            CDispatcher_SendError2Router(m->owner, msg_insert);
        }
    }
    return ret;
}
