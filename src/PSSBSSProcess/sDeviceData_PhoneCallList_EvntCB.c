/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceDataState {
    char pad00[0x10];
    union {
        unsigned int flags;
        struct {
            unsigned int b0 : 1;
            unsigned int suspended : 1;
        } b;
    } u;
};

struct DeviceData {
    void *owner;
    char pad04[12];
    void *gcfMsgMgr;
    char pad14[0x7c - 0x14];
    struct DeviceDataState st;
};

struct GcfNode {
    struct GcfNode *next;
    char pad04[16];
    union {
        const char *s;
        struct GcfNode *first;
        int i;
    } value;
};

struct GcfEvnt {
    char pad0[24];
    struct GcfNode *fields;
};

struct DD_call {
    int state;
    char number[64];
    int type;
    int cause;
};

struct DD_callListData {
    struct DeviceData *m;
    struct DD_call calls[8];
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void StarRec_PAL_MemFree(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int GCFStruct_GetNextFV4Name(struct GcfNode *root, const char *name, struct GcfNode **node) __asm__("FUN_08047660");
int GCFStruct_CountListElements(struct GcfNode *node, int *count) __asm__("FUN_080492d0");
int GCFMsgMgr_InsertEvent(void *mgr, void *ctx, void (*cb)(void *, int)) __asm__("FUN_08047d7c");
int PhoneCallstate_fromStr(const char *s, int *out) __asm__("FUN_0808a108");
int PhoneReleasecause_fromStr(const char *s, int *out) __asm__("FUN_0808a124");
void DD_GcfMsgMgr_Event_CallListCB(void *arg, int status) __asm__("FUN_0807e8b4");

extern const char msg_badGcf[] __asm__("s_082a0fc4");
extern const char key_callStateList[] __asm__("s_082a100c");
extern const char msg_stateListFailed[] __asm__("s_082a101c");
extern const char msg_stateListCount[] __asm__("s_082a1080");
extern const char key_numberList[] __asm__("s_082a10d4");
extern const char msg_numberListFailed[] __asm__("s_082a10e0");
extern const char msg_numberListCount[] __asm__("s_082a1140");
extern const char key_numberTypeList[] __asm__("s_082a1190");
extern const char msg_typeListFailed[] __asm__("s_082a11a4");
extern const char msg_typeListCount[] __asm__("s_082a120c");
extern const char key_releaseCauseList[] __asm__("s_082a1264");
extern const char msg_causeListFailed[] __asm__("s_082a1278");
extern const char msg_causeListCount[] __asm__("s_082a12e0");
extern const char msg_mallocFailed[] __asm__("s_082a1338");
extern const char msg_badStateList[] __asm__("s_082a1388");
extern const char msg_stateFailed[] __asm__("s_082a13d4");
extern const char msg_badCauseList[] __asm__("s_082a1424");
extern const char msg_causeFailed[] __asm__("s_082a1470");
extern const char msg_badNumberList[] __asm__("s_082a14c4");
extern const char msg_badTypeList[] __asm__("s_082a150c");
extern const char msg_suspending[] __asm__("s_082a1558");
extern const char msg_idle[] __asm__("s_082a15a4");
extern const char msg_insertFailed[] __asm__("s_082a15e8");

int sDeviceData_PhoneCallList_EvntCB(struct DeviceData *m, struct GcfEvnt *pEvntGCFStruct) __asm__("FUN_0808d31c");

int sDeviceData_PhoneCallList_EvntCB(struct DeviceData *m, struct GcfEvnt *pEvntGCFStruct)
{
    int ret = 0;
    struct GcfNode *stateList = 0;
    struct GcfNode *numberList = 0;
    struct GcfNode *typeList = 0;
    struct GcfNode *causeList = 0;
    int count = 0;
    int any = 0;
    struct DD_callListData *data = 0;
    int i;

    if (m == 0)
        ret = 1;
    else if (pEvntGCFStruct == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badGcf);
    } else {
        if (GCFStruct_GetNextFV4Name(pEvntGCFStruct->fields, key_callStateList, &stateList) != 0
            || GCFStruct_CountListElements(stateList, &count) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_stateListFailed);
        } else if (count != 8) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_stateListCount);
        } else if (GCFStruct_GetNextFV4Name(pEvntGCFStruct->fields, key_numberList, &numberList) != 0
                   || GCFStruct_CountListElements(numberList, &count) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_numberListFailed);
        } else if (count != 8) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_numberListCount);
        } else if (GCFStruct_GetNextFV4Name(pEvntGCFStruct->fields, key_numberTypeList, &typeList) != 0
                   || GCFStruct_CountListElements(typeList, &count) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_typeListFailed);
        } else if (count != 8) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_typeListCount);
        } else if (GCFStruct_GetNextFV4Name(pEvntGCFStruct->fields, key_releaseCauseList, &causeList) != 0
                   || GCFStruct_CountListElements(causeList, &count) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_causeListFailed);
        } else if (count != 8) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_causeListCount);
        } else {
            data = internStarRec_PAL_malloc(sizeof(*data));
            if (data == 0) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_mallocFailed);
            } else {
                StarRec_PAL_memset(data, 0, sizeof(*data));
                data->m = m;
                stateList = stateList->value.first;
                numberList = numberList->value.first;
                typeList = typeList->value.first;
                causeList = causeList->value.first;
                for (i = 0; i < 8 && ret == 0; i++) {
                    if (stateList == 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_badStateList);
                    } else if (PhoneCallstate_fromStr(stateList->value.s, &data->calls[i].state) == 1) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_stateFailed);
                    } else if (causeList == 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_badCauseList);
                    } else if (PhoneReleasecause_fromStr(causeList->value.s, &data->calls[i].cause) == 1) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_causeFailed);
                    } else if (numberList == 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_badNumberList);
                    } else if (typeList == 0) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_badTypeList);
                    } else {
                        StarRec_PAL_strncpy(data->calls[i].number, numberList->value.s, 63);
                        data->calls[i].type = typeList->value.i;
                        stateList = stateList->next;
                        causeList = causeList->next;
                        numberList = numberList->next;
                        typeList = typeList->next;
                        if (data->calls[i].state != 0)
                            any = 1;
                    }
                }
            }
        }
        if (any != 0) {
            if (!(m->st.u.flags & 2)) {
                m->st.u.b.suspended = 1;
                CDispatcher_SendInfo2Router(m->owner, msg_suspending);
            }
        } else if (m->st.u.flags & 2) {
            m->st.u.b.suspended = 0;
            CDispatcher_SendInfo2Router(m->owner, msg_idle);
        }
        if (ret == 0) {
            if (GCFMsgMgr_InsertEvent(m->gcfMsgMgr, data, DD_GcfMsgMgr_Event_CallListCB) != 0) {
                StarRec_PAL_MemFree(data);
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_insertFailed);
            }
        } else
            StarRec_PAL_MemFree(data);
    }
    return ret;
}
