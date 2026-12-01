/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Phonebook {
    void *owner;
    char pad04[0x0c - 0x04];
    void *gcfMsgMgr;
};

struct PB_vcardEntry {
    struct Phonebook *m;
    char address[20];
    int status;
    int index;
    char name[256];
    char number[64];
    int category;
    int numberType;
    char sound[256];
    int class_;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **ident) __asm__("FUN_08048620");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void)) __asm__("FUN_08047d7c");
int EvStatus_fromStr(const char *s, int *out) __asm__("FUN_0805c650");
int PbCat_fromStr(const char *s, int *out) __asm__("FUN_0805c4ac");
enum VCardClass { VCARD_CLASS_0 };
int VCardClass_fromStr(const char *s, enum VCardClass *out) __asm__("FUN_0805c6f8");
void PB_GcfMsgMgr_Event_VCardNewEntryCB(void) __asm__("FUN_08053b3c");

extern const char msg_noEvnt[] __asm__("s_0825ee60");
extern const char id_address[] __asm__("s_0825a994");
extern const char msg_address[] __asm__("s_0825eeb0");
extern const char id_status[] __asm__("s_0825d918");
extern const char msg_status[] __asm__("s_0825ef10");
extern const char msg_statusId[] __asm__("s_0825ef74");
extern const char id_category[] __asm__("s_0825c170");
extern const char msg_category[] __asm__("s_0825efcc");
extern const char msg_categoryId[] __asm__("s_0825f030");
extern const char id_index[] __asm__("s_0825c050");
extern const char msg_index[] __asm__("s_0825f084");
extern const char id_name[] __asm__("s_0825dad0");
extern const char msg_name[] __asm__("s_0825f0e4");
extern const char id_number[] __asm__("s_0825c110");
extern const char msg_number[] __asm__("s_0825f140");
extern const char id_numberType[] __asm__("s_0825c1d8");
extern const char msg_numberType[] __asm__("s_0825f1a0");
extern const char id_sound[] __asm__("s_0825c244");
extern const char msg_sound[] __asm__("s_0825f204");
extern const char id_class[] __asm__("s_0825c2a4");
extern const char msg_class[] __asm__("s_0825f260");
extern const char msg_classId[] __asm__("s_0825f2bc");
extern const char msg_malloc[] __asm__("s_0825f310");
extern const char msg_insert[] __asm__("s_0825f364");

int sPhonebook_VCardNewPhoneookEntry_EvntCB(struct Phonebook *m, void *ev) __asm__("FUN_0805f2c0");

int sPhonebook_VCardNewPhoneookEntry_EvntCB(struct Phonebook *m, void *ev)
{
    int ret = 0;
    const char *address;
    const char *statusStr;
    int status;
    const char *categoryStr;
    int category;
    int *index;
    const char *name;
    const char *number;
    int *numberType;
    const char *sound;
    const char *classStr;
    enum VCardClass class_;
    struct PB_vcardEntry *e;

    index = 0;
    numberType = 0;
    name = 0;
    number = 0;
    categoryStr = 0;
    address = 0;
    statusStr = 0;
    classStr = 0;
    sound = 0;
    status = 0;
    class_ = 0;
    category = 0;

    if (m == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEvnt);
    } else if (GCFStruct_GetString(ev, id_address, &address) != 0)
        CDispatcher_SendError2Router(m->owner, msg_address);
    else if (GCFStruct_GetIdentifier(ev, id_status, &statusStr) != 0)
        CDispatcher_SendError2Router(m->owner, msg_status);
    else if (EvStatus_fromStr(statusStr, &status) == 1)
        CDispatcher_SendError2Router(m->owner, msg_statusId);
    else {
        if (status != 2) {
            if (GCFStruct_GetIdentifier(ev, id_category, &categoryStr) != 0)
                CDispatcher_SendError2Router(m->owner, msg_category);
            else if (PbCat_fromStr(categoryStr, &category) == 1)
                CDispatcher_SendError2Router(m->owner, msg_categoryId);
            else if (GCFStruct_GetInteger(ev, id_index, &index) != 0)
                CDispatcher_SendError2Router(m->owner, msg_index);
            else if (GCFStruct_GetString(ev, id_name, &name) != 0)
                CDispatcher_SendError2Router(m->owner, msg_name);
            else if (GCFStruct_GetString(ev, id_number, &number) != 0)
                CDispatcher_SendError2Router(m->owner, msg_number);
            else if (GCFStruct_GetInteger(ev, id_numberType, &numberType) != 0)
                CDispatcher_SendError2Router(m->owner, msg_numberType);
            else if (GCFStruct_GetString(ev, id_sound, &sound) != 0)
                CDispatcher_SendError2Router(m->owner, msg_sound);
            else if (GCFStruct_GetIdentifier(ev, id_class, &classStr) != 0)
                CDispatcher_SendError2Router(m->owner, msg_class);
            else if (VCardClass_fromStr(classStr, &class_) == 1)
                CDispatcher_SendError2Router(m->owner, msg_classId);
        }
        if ((e = internStarRec_PAL_malloc(sizeof(*e))) == 0)
            CDispatcher_SendError2Router(m->owner, msg_malloc);
        else {
            StarRec_PAL_memset(e, 0, sizeof(*e));
            e->m = m;
            e->status = status;
            StarRec_PAL_strncpy(e->address, address, 18);
            if (status != 2) {
                if (index != 0)
                    e->index = *index;
                if (numberType != 0)
                    e->numberType = *numberType;
                StarRec_PAL_strncpy(e->name, name, 256);
                StarRec_PAL_strncpy(e->number, number, 64);
                StarRec_PAL_strncpy(e->sound, sound, 256);
                e->class_ = class_;
                e->category = category;
            }
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, e, PB_GcfMsgMgr_Event_VCardNewEntryCB) != 0) {
                internStarRec_PAL_free(e);
                CDispatcher_SendError2Router(m->owner, msg_insert);
            }
        }
    }
    return ret;
}
