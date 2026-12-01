/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
};

struct PbNumber {
    char number[68];
    int catCount;
    unsigned char cat[88 - 72];
};

struct PbEntry {
    int status;
    int index;
    char pad08[138 - 8];
    char name[267 - 138];
    char sound[397 - 267];
    char cls[462 - 397];
    char luid[532 - 462];
    struct PbNumber numbers[1];
};

struct PbPropertyEvt {
    struct DataAccess *m;
    struct PbEntry *entry;
    int idx;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *ident, int value) __asm__("FUN_080470b0");
int GCFStruct_AppendStringFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08046764");
int EvStatus_toStr(int v, const char **out) __asm__("FUN_08062638");
int PbCat_toStr(int v, const char **out) __asm__("FUN_080625e4");
int VCardClass_toStr(int v, const char **out) __asm__("FUN_08062654");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
char *sDA_StrToUpper(char *s, int n) __asm__("FUN_080bc64c");

extern const char msg_status[] __asm__("s_082dd75c");
extern const char id_status[] __asm__("s_082dbed8");
extern const char msg_appendStatus[] __asm__("s_082dd7b4");
extern const char id_index[] __asm__("s_082dd80c");
extern const char msg_appendIndex[] __asm__("s_082dd814");
extern const char str_empty[] __asm__("s_082dd334");
extern const char id_name[] __asm__("s_082da92c");
extern const char msg_appendName[] __asm__("s_082dd86c");
extern const char id_numberType[] __asm__("s_082dd8c4");
extern const char msg_appendNumberType[] __asm__("s_082dd8d0");
extern const char id_number[] __asm__("s_082dd92c");
extern const char msg_appendNumber[] __asm__("s_082dd934");
extern const char msg_category[] __asm__("s_082dd98c");
extern const char id_category[] __asm__("s_082dd9e8");
extern const char msg_append[] __asm__("s_082dd22c");
extern const char id_sound[] __asm__("s_082dd9f4");
extern const char msg_appendSound[] __asm__("s_082dd9fc");
extern const char str_public[] __asm__("s_082dda54");
extern const char str_private[] __asm__("s_082dda5c");
extern const char str_confidential[] __asm__("s_082dda64");
extern const char id_class[] __asm__("s_082dda74");
extern const char id_luid[] __asm__("s_082dda7c");

int sPDIPropertyEventComposeFunc(void *gcf, struct PbPropertyEvt *e) __asm__("FUN_080bcdec");

int sPDIPropertyEventComposeFunc(void *gcf, struct PbPropertyEvt *e)
{
    int ret = 0;
    const char *str = 0;
    struct PbNumber *num;
    int cat;
    int cls;

    if (gcf == 0)
        ret = 2;
    else if (e == 0)
        ret = 2;
    else if (e->m == 0 || e->entry == 0)
        ret = 2;
    else {
        num = &e->entry->numbers[e->idx];
        if (EvStatus_toStr(e->entry->status, &str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_status);
        } else if (GCFStruct_AppendIdentFV(gcf, id_status, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendStatus);
        }
        if (GCFStruct_AppendIntFV(gcf, id_index, e->entry->status == 2 ? 0 : e->entry->index) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendIndex);
        }
        if (e->entry->status == 2)
            str = str_empty;
        else
            str = e->entry->name;
        if (GCFStruct_AppendStringFV(gcf, id_name, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendName);
        }
        if (GCFStruct_AppendIntFV(gcf, id_numberType, 0) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendNumberType);
        }
        if (e->entry->status == 2)
            str = str_empty;
        else
            str = num->number;
        if (GCFStruct_AppendStringFV(gcf, id_number, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendNumber);
        }
        cat = 0;
        if (e->entry->status != 2) {
            register int cnt __asm__("r2") = num->catCount;
            if (cnt != 0 && num->catCount > 0)
                cat = num->cat[0];
        }
        if (PbCat_toStr(cat, &str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_category);
        }
        if (GCFStruct_AppendIdentFV(gcf, id_category, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_append);
        }
        if (e->entry->status == 2 || e->entry->sound == 0)
            str = str_empty;
        else
            str = e->entry->sound;
        if (GCFStruct_AppendStringFV(gcf, id_sound, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_appendSound);
        }
        {
            register struct PbEntry *ent __asm__("r1") = e->entry;
            if (ent->status != 2 && e->entry->cls[0] != 0) {
                sDA_StrToUpper(e->entry->cls, StarRec_PAL_strlen(e->entry->cls));
                if (StarRec_PAL_strcmp(e->entry->cls, str_public) == 0)
                    cls = 1;
                else if (StarRec_PAL_strcmp(e->entry->cls, str_private) == 0)
                    cls = 2;
                else if (StarRec_PAL_strcmp(e->entry->cls, str_confidential) == 0)
                    cls = 3;
                else
                    cls = 0;
            } else
                cls = 0;
        }
        if (VCardClass_toStr(cls, &str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_status);
        } else if (GCFStruct_AppendIdentFV(gcf, id_class, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_append);
        }
        if (e->entry->status == 2)
            str = str_empty;
        else
            str = e->entry->luid;
        if (GCFStruct_AppendStringFV(gcf, id_luid, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(e->m->owner, msg_append);
        }
    }
    return ret;
}
