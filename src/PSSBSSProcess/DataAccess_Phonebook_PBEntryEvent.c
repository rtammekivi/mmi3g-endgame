/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccess {
    void *owner;
    char pad04[0x38 - 0x04];
    void *eventDestination;
};

struct DA_pbEntry {
    char name[0x101];
    char number[0x144 - 0x101];
    unsigned int category;
};

struct DA_vcEntry {
    char pad000[0x780];
    char sound[0xea0 - 0x780];
    unsigned int class_;
    char luid[1];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendGCFStruct2Router(void *owner, void *gcf) __asm__("FUN_08048134");
int GCFStruct_CreateEvnt(void *dest, const char *name, void **gcf) __asm__("FUN_08048ab8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_AppendStringFV(void *gcf, const char *key, const char *value) __asm__("FUN_08046764");
int GCFStruct_AppendIdentFV(void *gcf, const char *ident, const char *value) __asm__("FUN_08047b84");
int GCFStruct_AppendIntFV(void *gcf, const char *key, int value) __asm__("FUN_080470b0");
int EvStatus_toStr(int v, const char **out) __asm__("FUN_08062638");
int PbCat_toStr(int v, const char **out) __asm__("FUN_080625e4");

extern const char ev_entry[] __asm__("s_08265f94");
extern const char key_status[] __asm__("s_08266054");
extern const char key_index[] __asm__("s_082660f8");
extern const char key_name[] __asm__("s_08266168");
extern const char key_numberType[] __asm__("s_082661cc");
extern const char key_number[] __asm__("s_0826623c");
extern const char key_category[] __asm__("s_082662f8");
extern const char key_sound[] __asm__("s_08266364");
extern const char key_class[] __asm__("s_082663f0");
extern const char key_luid[] __asm__("s_08266454");
extern const char str_empty[] __asm__("d_08266162+2");
extern const char str_unknown[] __asm__("s_082663c8");
extern const char str_private[] __asm__("s_082663d0");
extern const char str_confidential[] __asm__("s_082663d8");
extern const char str_public[] __asm__("s_082663e8");
extern const char msg_noDest[] __asm__("s_08265f54");
extern const char msg_create[] __asm__("s_08265fb4");
extern const char msg_statusStr[] __asm__("s_08265ff8");
extern const char msg_status[] __asm__("s_0826605c");
extern const char msg_noIndex[] __asm__("s_082660b8");
extern const char msg_index[] __asm__("s_08266100");
extern const char msg_name[] __asm__("s_08266170");
extern const char msg_numberType[] __asm__("s_082661d8");
extern const char msg_number[] __asm__("s_08266244");
extern const char msg_categoryStr[] __asm__("s_082662a0");
extern const char msg_category[] __asm__("s_08266304");
extern const char msg_sound[] __asm__("s_0826636c");
extern const char msg_class[] __asm__("s_082663f8");
extern const char msg_send[] __asm__("s_0826645c");

int DataAccess_Phonebook_PBEntryEvent(struct DataAccess *m, int status, struct DA_pbEntry *entry, int index,
                                      struct DA_vcEntry *vc) __asm__("FUN_08062c1c");

int DataAccess_Phonebook_PBEntryEvent(struct DataAccess *m, int status, struct DA_pbEntry *entry, int index,
                                      struct DA_vcEntry *vc)
{
    int ret = 0;
    void *gcf = 0;
    const char *str = 0;
    int idx = 0;
    int cat;

    if (m == 0 || m->owner == 0)
        ret = 1;
    else if (m->eventDestination == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noDest);
    } else if (GCFStruct_CreateEvnt(m->eventDestination, ev_entry, &gcf) != 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_create);
    } else {
        if (EvStatus_toStr(status, &str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_statusStr);
            GCFStruct_FreeGCFStruct(gcf);
        } else if (GCFStruct_AppendIdentFV(gcf, key_status, str) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_status);
            GCFStruct_FreeGCFStruct(gcf);
        } else {
            if (index < 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_noIndex);
            }
            if (status != 2)
                idx = index;
            if (GCFStruct_AppendIntFV(gcf, key_index, idx) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_index);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if ((status == 2) | (entry == 0))
                str = str_empty;
            else
                str = entry->name;
            if (GCFStruct_AppendStringFV(gcf, key_name, str) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_name);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if (GCFStruct_AppendIntFV(gcf, key_numberType, 0) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_numberType);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if ((status == 2) | (entry == 0))
                str = str_empty;
            else
                str = entry->number;
            if (GCFStruct_AppendStringFV(gcf, key_number, str) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_number);
                GCFStruct_FreeGCFStruct(gcf);
            }
            cat = 0;
            if ((status == 2) | (entry == 0))
                ;
            else {
                unsigned int c = entry->category;

                __asm__ ("" : "+r" (c) : : "r2", "r3", "r7");
                switch (c) {
                case 0:
                    cat = 26;
                    break;
                case 1:
                    cat = 25;
                    break;
                case 3:
                    cat = 27;
                    break;
                case 4:
                    cat = 30;
                    break;
                case 5:
                    cat = 29;
                    break;
                case 6:
                    cat = 28;
                    break;
                case 2:
                case 7:
                    cat = 31;
                    break;
                case 8:
                    cat = 1;
                    break;
                case 9:
                    cat = 24;
                    break;
                }
            }
            if (PbCat_toStr(cat, &str) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_categoryStr);
                GCFStruct_FreeGCFStruct(gcf);
            } else if (GCFStruct_AppendIdentFV(gcf, key_category, str) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_category);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if ((status == 2) | (vc == 0))
                str = str_empty;
            else
                str = vc->sound;
            if (GCFStruct_AppendStringFV(gcf, key_sound, str) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sound);
                GCFStruct_FreeGCFStruct(gcf);
            }
            if ((status == 2) | (vc == 0))
                str = str_unknown;
            else {
                switch (vc->class_) {
                case 1:
                    str = str_public;
                    break;
                case 2:
                    str = str_private;
                    break;
                case 3:
                    str = str_confidential;
                    break;
                default:
                    str = str_public;
                    break;
                }
            }
            if (GCFStruct_AppendIdentFV(gcf, key_class, str) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_class);
        __asm__ volatile ("" : : "r" (entry));
                GCFStruct_FreeGCFStruct(gcf);
            }
            if ((status == 2) | (vc == 0))
                str = str_empty;
            else
                str = vc->luid;
            if (GCFStruct_AppendStringFV(gcf, key_luid, str) != 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sound);
                GCFStruct_FreeGCFStruct(gcf);
            }
        }
        if (CDispatcher_SendGCFStruct2Router(m->owner, gcf) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_send);
            GCFStruct_FreeGCFStruct(gcf);
        }
    }
    return ret;
}
