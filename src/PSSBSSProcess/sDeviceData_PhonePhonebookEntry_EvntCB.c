/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DD {
    void *owner;
    char pad04[0x8c - 0x04];
    unsigned int entriesEnabled : 1;
    unsigned int flagsRest : 31;
    char pad90[0xec - 0x90];
    int msgQueue;
};

struct DD_pbEntryMsg {
    int type;
    int index;
    char name[64];
    char number[64];
    int category;
    char pad8c[0xd4 - 0x8c];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int GCFStruct_GetString(void *gcf, const char *key, char **value) __asm__("FUN_08048268");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int MsgQueue_TrySendMsg(int q, void *msg, int flags) __asm__("FUN_08048c78");
int DeviceData_GetControlMode(struct DD *m) __asm__("FUN_0807ba30");
int DD_CategoryID(const char *s, int *out) __asm__("FUN_08089b1c");

extern const char msg_badGcf[] __asm__("s_0829e25c");
extern const char msg_ignore[] __asm__("s_0829e2ac");
extern const char msg_notEnabled[] __asm__("s_0829e2f0");
extern const char id_index[] __asm__("s_0829e348");
extern const char msg_getIndex[] __asm__("s_0829e350");
extern const char id_category[] __asm__("s_0829e3ac");
extern const char msg_getCategory[] __asm__("s_0829e3b8");
extern const char id_name[] __asm__("s_0829e41c");
extern const char msg_getName[] __asm__("s_0829e424");
extern const char id_number[] __asm__("s_0829e488");
extern const char msg_getNumber[] __asm__("s_0829e490");
extern const char id_numberType[] __asm__("s_0829e4ec");
extern const char msg_getNumberType[] __asm__("s_0829e4f8");
extern const char msg_malloc[] __asm__("s_0829e55c");
extern const char msg_categoryId[] __asm__("s_0829e5b4");
extern const char msg_sendMsg[] __asm__("s_0829e604");

int sDeviceData_PhonePhonebookEntry_EvntCB(struct DD *m, void *pEvntGCFStruct) __asm__("FUN_0808b930");

int sDeviceData_PhonePhonebookEntry_EvntCB(struct DD *m, void *pEvntGCFStruct)
{
    int ret = 0;
    char *name = 0;
    char *number = 0;
    const char *category = 0;
    int *index = 0;
    int *numberType = 0;
    struct DD_pbEntryMsg *msg = 0;

    if (m == 0)
        ret = 1;
    else if (pEvntGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badGcf);
    } else if (DeviceData_GetControlMode(m) != 2)
        CDispatcher_SendInfo2Router(m->owner, msg_ignore);
    else if (m->entriesEnabled == 0)
        CDispatcher_SendError2Router(m->owner, msg_notEnabled);
    else if (GCFStruct_GetInteger(pEvntGCFStruct, id_index, &index) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getIndex);
    else if (GCFStruct_GetIdentifier(pEvntGCFStruct, id_category, &category) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getCategory);
    else if (GCFStruct_GetString(pEvntGCFStruct, id_name, &name) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getName);
    else if (GCFStruct_GetString(pEvntGCFStruct, id_number, &number) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getNumber);
    else if (GCFStruct_GetInteger(pEvntGCFStruct, id_numberType, &numberType) != 0)
        CDispatcher_SendError2Router(m->owner, msg_getNumberType);
    else if ((msg = internStarRec_PAL_malloc(sizeof(*msg))) == 0)
        CDispatcher_SendError2Router(m->owner, msg_malloc);
    else {
        StarRec_PAL_memset(msg, 0, sizeof(*msg));
        msg->type = 0;
        if (DD_CategoryID(category, &msg->category) == 1)
            CDispatcher_SendError2Router(m->owner, msg_categoryId);
        else {
            msg->index = *index;
            StarRec_PAL_strncpy(msg->name, name, 63);
            StarRec_PAL_strncpy(msg->number, number, 63);
            if (MsgQueue_TrySendMsg(m->msgQueue, msg, 0) != 0)
                CDispatcher_SendError2Router(m->owner, msg_sendMsg);
            else
                msg = 0;
        }
    }
    if (msg != 0)
        internStarRec_PAL_free(msg);
    return ret;
}
