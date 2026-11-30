/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad004[0xd0 - 0x004];
    unsigned int flags;
    char pad0d4[0x380 - 0x0d4];
    int queue;
};

struct PbEntry {
    int f0;
    int index;
    char name[256];
    char number[64];
    int category;
    char pad14c[0x254 - 0x14c];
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
int PB_CategoryID(const char *s, int *out) __asm__("FUN_0805c4ac");
int MsgQueue_TrySendMsg(int q, void *msg, int prio) __asm__("FUN_08048c78");
int Phonebook_GetControlMode(struct Phonebook *m) __asm__("FUN_08053858");

extern const char msg_noEvnt[] __asm__("s_0825df48");
extern const char msg_ignore[] __asm__("s_0825df98");
extern const char msg_notEnabled[] __asm__("s_0825dfdc");
extern const char id_index[] __asm__("s_0825c050");
extern const char msg_index[] __asm__("s_0825e034");
extern const char id_category[] __asm__("s_0825c170");
extern const char msg_category[] __asm__("s_0825e090");
extern const char id_name[] __asm__("s_0825dad0");
extern const char msg_name[] __asm__("s_0825e0f4");
extern const char id_number[] __asm__("s_0825c110");
extern const char msg_number[] __asm__("s_0825e158");
extern const char id_numberType[] __asm__("s_0825c1d8");
extern const char msg_numberType[] __asm__("s_0825e1b4");
extern const char msg_malloc[] __asm__("s_0825e214");
extern const char msg_categoryId[] __asm__("s_0825e268");
extern const char msg_send[] __asm__("s_0825e2b8");

int sPhonebook_PhonePhonebookEntry_EvntCB(struct Phonebook *pb, void *ev) __asm__("FUN_0805e9a8");

int sPhonebook_PhonePhonebookEntry_EvntCB(struct Phonebook *pb, void *ev)
{
    int ret = 1;
    int *index;
    const char *category;
    const char *name;
    const char *number;
    int *numberType;
    struct PbEntry *e;

    name = 0;
    number = 0;
    category = 0;
    index = 0;
    numberType = 0;

    if (pb == 0)
        ;
    else if (ev == 0)
        CDispatcher_SendError2Router(pb->owner, msg_noEvnt);
    else if (Phonebook_GetControlMode(pb) != 2)
        CDispatcher_SendInfo2Router(pb->owner, msg_ignore);
    else if (!(pb->flags & 1))
        CDispatcher_SendError2Router(pb->owner, msg_notEnabled);
    else if (GCFStruct_GetInteger(ev, id_index, &index) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_index);
    else if (GCFStruct_GetIdentifier(ev, id_category, &category) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_category);
    else if (GCFStruct_GetString(ev, id_name, &name) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_name);
    else if (GCFStruct_GetString(ev, id_number, &number) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_number);
    else if (GCFStruct_GetInteger(ev, id_numberType, &numberType) != 0)
        CDispatcher_SendError2Router(pb->owner, msg_numberType);
    else if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0)
        CDispatcher_SendError2Router(pb->owner, msg_malloc);
    else {
        StarRec_PAL_memset(e, 0, sizeof(*e));
        if (PB_CategoryID(category, &e->category) == 1) {
            internStarRec_PAL_free(e);
            CDispatcher_SendError2Router(pb->owner, msg_categoryId);
        } else {
            e->index = *index;
            StarRec_PAL_strncpy(e->name, name, 255);
            StarRec_PAL_strncpy(e->number, number, 63);
            if (MsgQueue_TrySendMsg(pb->queue, e, 0) != 0) {
                internStarRec_PAL_free(e);
                CDispatcher_SendError2Router(pb->owner, msg_send);
            } else
                ret = 0;
        }
    }
    return ret;
}
