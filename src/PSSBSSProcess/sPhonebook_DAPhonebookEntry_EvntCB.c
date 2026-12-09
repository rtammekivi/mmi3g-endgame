/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad04[0xd0 - 0x04];
    unsigned int flags;
    char pad0d4[0x380 - 0xd4];
    int msgQueue;
};

struct PB_entryMsg {
    int type;
    int index;
    char name[256];
    char number[64];
    int category;
    int f14c;
    char sound[256];
    int f250;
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
int MsgQueue_TrySendMsg(int q, void *msg, int prio) __asm__("FUN_08048c78");
int Phonebook_GetControlMode(struct Phonebook *m) __asm__("FUN_08053858");
int EvStatus_fromStr(const char *s, int *out) __asm__("FUN_0805c650");
int PbCat_fromStr(const char *s, int *out) __asm__("FUN_0805c4ac");
int VCardClass_fromStr(const char *s, int *out) __asm__("FUN_0805c6f8");

extern const char msg_noEvnt[] __asm__("s_0825d838");
extern const char msg_ignore[] __asm__("s_0825d884");
extern const char msg_notEnabled[] __asm__("s_0825d8c4");
extern const char id_status[] __asm__("s_0825d918");
extern const char msg_status[] __asm__("s_0825d920");
extern const char msg_statusId[] __asm__("s_0825d978");
extern const char id_category[] __asm__("s_0825c170");
extern const char msg_category[] __asm__("s_0825d9cc");
extern const char msg_categoryId[] __asm__("s_0825da2c");
extern const char id_index[] __asm__("s_0825c050");
extern const char msg_index[] __asm__("s_0825da78");
extern const char id_name[] __asm__("s_0825dad0");
extern const char msg_name[] __asm__("s_0825dad8");
extern const char id_number[] __asm__("s_0825c110");
extern const char msg_number[] __asm__("s_0825db30");
extern const char id_sound[] __asm__("s_0825c244");
extern const char msg_sound[] __asm__("s_0825db88");
extern const char id_class[] __asm__("s_0825c2a4");
extern const char msg_class[] __asm__("s_0825dbe0");
extern const char msg_classId[] __asm__("s_0825dc3c");
extern const char msg_malloc[] __asm__("s_0825dc8c");
extern const char msg_send[] __asm__("s_0825dce0");

int sPhonebook_DAPhonebookEntry_EvntCB(struct Phonebook *m, void *ev) __asm__("FUN_0805e5b8");

int sPhonebook_DAPhonebookEntry_EvntCB(struct Phonebook *m, void *ev)
{
    int ret = 0;
    const char *statusStr;
    int status;
    const char *categoryStr;
    int category;
    int *index;
    const char *name;
    const char *number;
    const char *sound;
    const char *classStr;
    int class_;
    int rc;
    struct PB_entryMsg *e;

    name = 0;
    number = 0;
    statusStr = 0;
    categoryStr = 0;
    category = 0;
    sound = 0;
    classStr = 0;
    class_ = 0;
    index = 0;
    status = 2;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (Phonebook_GetControlMode(m) != 2)
        CDispatcher_SendInfo2Router(m->owner, msg_ignore);
    else if (!(m->flags & 1))
        CDispatcher_SendError2Router(m->owner, msg_notEnabled);
    else if (GCFStruct_GetIdentifier(ev, id_status, &statusStr) != 0)
        CDispatcher_SendError2Router(m->owner, msg_status);
    else if (EvStatus_fromStr(statusStr, &status) == 1)
        CDispatcher_SendError2Router(m->owner, msg_statusId);
    else if (status == 2)
        ;
    else if (GCFStruct_GetIdentifier(ev, id_category, &categoryStr) != 0)
        CDispatcher_SendError2Router(m->owner, msg_category);
    else if (PbCat_fromStr(categoryStr, &category) == 1)
        CDispatcher_SendError2Router(m->owner, msg_categoryId);
    else if (GCFStruct_GetInteger(ev, id_index, &index) != 0)
        CDispatcher_SendError2Router(m->owner, msg_index);
    else if (GCFStruct_GetString(ev, id_name, &name) != 0)
        CDispatcher_SendError2Router(m->owner, msg_name);
    else if (GCFStruct_GetString(ev, id_number, &number) != 0)
        CDispatcher_SendError2Router(m->owner, msg_number);
    else if (GCFStruct_GetString(ev, id_sound, &sound) != 0)
        CDispatcher_SendError2Router(m->owner, msg_sound);
    else if ((rc = GCFStruct_GetIdentifier(ev, id_class, &classStr)) != 0)
        CDispatcher_SendError2Router(m->owner, msg_class);
    else if (VCardClass_fromStr(classStr, &class_) == 1)
        CDispatcher_SendError2Router(m->owner, msg_classId);
    else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0)
        CDispatcher_SendError2Router(m->owner, msg_malloc);
    else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        e->type = rc;
        e->index = *index;
        e->category = category;
        StarRec_PAL_strncpy(e->name, name, 255);
        StarRec_PAL_strncpy(e->number, number, 63);
        StarRec_PAL_strncpy(e->sound, sound, 255);
        if (MsgQueue_TrySendMsg(m->msgQueue, e, 0) != 0) {
            internStarRec_PAL_free(e);
            CDispatcher_SendError2Router(m->owner, msg_send);
        }
    }
    return ret;
}
