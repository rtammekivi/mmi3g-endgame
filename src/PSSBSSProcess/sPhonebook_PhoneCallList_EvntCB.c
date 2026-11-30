/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfNode {
    struct GcfNode *next;
    int f04[4];
    union {
        struct GcfNode *child;
        char *name;
    } u;
};

struct Gcf {
    char pad00[0x18];
    void *fields;
};

struct PhonebookState {
    char pad00[0x14];
    union {
        unsigned int flags;
        struct {
            unsigned int b0 : 1;
            unsigned int b1 : 1;
            unsigned int suspended : 1;
        } b;
    } u;
};

struct Phonebook {
    void *owner;
    char pad004[0xbc - 0x004];
    struct PhonebookState st;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int Phonebook_GetControlMode(struct Phonebook *m) __asm__("FUN_08053858");
int GCFStruct_GetNextFV4Name(void *fields, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int PhoneCallstate_fromStr(const char *s, int *out) __asm__("FUN_0805c74c");

extern const char msg_noEvnt[] __asm__("s_0825fecc");
extern const char key_callStateList[] __asm__("s_0825ff14");
extern const char msg_getNextFailed[] __asm__("s_0825ff24");
extern const char msg_stateFailed[] __asm__("s_0825ff88");
extern const char msg_suspending[] __asm__("s_0825ffd8");
extern const char msg_running[] __asm__("s_08260020");

int sPhonebook_PhoneCallList_EvntCB(struct Phonebook *pb, struct Gcf *ev) __asm__("FUN_0805fd4c");

int sPhonebook_PhoneCallList_EvntCB(struct Phonebook *pb, struct Gcf *ev)
{
    int ret = 0;
    struct GcfNode *list = 0;
    int count = 0;
    int state = 0;
    struct GcfNode *item;

    if (pb == 0)
        ret = 1;
    else if (ev == 0) {
        ret = 1;
        CDispatcher_SendError2Router(pb->owner, msg_noEvnt);
    } else if (Phonebook_GetControlMode(pb) == 2) {
        if (GCFStruct_GetNextFV4Name(ev->fields, key_callStateList, &list) != 0
            || GCFStruct_CountListElements(list, &count) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(pb->owner, msg_getNextFailed);
        } else if (count > 0) {
            item = list->u.child;
            while (item != 0) {
                if (PhoneCallstate_fromStr(item->u.name, &state) == 1) {
                    ret = 1;
                    item = 0;
                    CDispatcher_SendError2Router(pb->owner, msg_stateFailed);
                } else if (state != 0)
                    item = 0;
                else
                    item = item->next;
            }
        }
        if (state != 0) {
            if (!(pb->st.u.flags & 4)) {
                pb->st.u.b.suspended = 1;
                CDispatcher_SendInfo2Router(pb->owner, msg_suspending);
            }
        } else if (pb->st.u.flags & 4) {
            pb->st.u.b.suspended = 0;
            CDispatcher_SendInfo2Router(pb->owner, msg_running);
        }
    }
    return ret;
}
