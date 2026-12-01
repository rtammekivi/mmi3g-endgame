/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DA_pbEntry {
    int state;
    int count;
};

struct DataAccess {
    void *owner;
    char pad04[56 - 4];
    void *eventDest;
    char pad3c[100 - 60];
    unsigned char keyEnabled[160 - 100];
    void *eventMgr;
    char pada4[0x2b4 - 0xa4];
    struct DA_pbEntry *pbEntry;
};

struct DA_vcardItem {
    unsigned char valid;
    char pad[88 - 1];
};

struct DA_vcardContainer {
    int state;
    int pad4;
    char firstName[65];
    char lastName[65];
    char fullName[0x81];
    char pad10b[0x210 - 0x10b];
    int count;
    struct DA_vcardItem items[1];
};

struct DA_pbEntryEvt {
    struct DataAccess *m;
    struct DA_vcardContainer *vc;
    int index;
    const char *typeStr;
    const char *keyStr;
    unsigned long type;
    unsigned int key;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
char *StarRec_PAL_strncat(char *dst, const char *src, int n) __asm__("FUN_0804840c");
int VCardToken_toStr(int v, const char **out) __asm__("FUN_080626fc");
int VCardProperty_toStr(int v, const char **out) __asm__("FUN_08062718");
int sPDIPropertyEventComposeFunc2(void *gcf, void *data) __asm__("FUN_080bcdec");

extern const char d_space[] __asm__("d_082dd036");
extern const char msg_noEventDest[] __asm__("s_082dce60");
extern const char msg_badType[] __asm__("s_082dcea4");
extern const char msg_badKey[] __asm__("s_082dcee8");
extern const char msg_noContainer[] __asm__("s_082dcf2c");
extern const char msg_typeString[] __asm__("s_082dcf78");
extern const char msg_keyString[] __asm__("s_082dcfd8");
extern const char str_evPhonebookEntry[] __asm__("s_082dd03c");
extern const char msg_sendFailed[] __asm__("s_082dd05c");
extern const char msg_sendLastFailed[] __asm__("s_082dd0ac");

int DataAccess_Phonebook_PDIPropertyEvent(struct DataAccess *m, struct DA_vcardContainer *vc, unsigned int type,
                                          const unsigned int key) __asm__("FUN_080bc34c");

int DataAccess_Phonebook_PDIPropertyEvent(struct DataAccess *m, struct DA_vcardContainer *vc, unsigned int type,
                                          const unsigned int key)
{
    int ret = 0;
    const char *typeStr = 0;
    const char *keyStr = 0;
    struct DA_pbEntryEvt evt;
    int i;
    int r;

    if (m == 0 || m->owner == 0)
        ret = 1;
    else if (m->eventDest == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noEventDest);
    } else if (type > 3) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badType);
    } else if (key > 40) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_badKey);
    } else if (vc == 0) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_noContainer);
    } else if (VCardToken_toStr(type, &typeStr) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_typeString);
    } else if (VCardProperty_toStr(key, &keyStr) == 1) {
        ret = 1;
        CDispatcher_SendError2Router(m->owner, msg_keyString);
    } else if (m->keyEnabled[key] != 0) {
        if (vc->state != 2) {
            StarRec_PAL_memset(vc->fullName, 0, sizeof(vc->fullName));
            if (StarRec_PAL_strlen(vc->firstName) != 0)
                StarRec_PAL_strncpy(vc->fullName, vc->firstName, 64);
            if (StarRec_PAL_strlen(vc->lastName) != 0) {
                StarRec_PAL_strcat(vc->fullName, d_space + 2);
                StarRec_PAL_strncat(vc->fullName, vc->lastName, 64);
            }
            for (i = 0; i < vc->count; i++) {
                if (vc->items[i].valid != 0) {
                    evt.m = m;
                    *(struct DA_pbEntry **)&evt.vc = (struct DA_pbEntry *)vc;
                    evt.index = i;
                    evt.typeStr = typeStr;
                    *(int *)&evt.keyStr = (int)keyStr;
                    evt.type = type;
                    evt.key = key;
                    m->pbEntry->count++;
                    r = EventMgr_Send(m->eventMgr, str_evPhonebookEntry, &evt, sPDIPropertyEventComposeFunc2);
                    if (r != 0 && r != 3) {
                        ret = 1;
                        CDispatcher_SendError2Router(m->owner, msg_sendFailed);
                    }
                    if (m->pbEntry->state == 0)
                        m->pbEntry->state = 1;
                }
            }
        } else {
            evt.typeStr = typeStr;
            evt.keyStr = keyStr;
            evt.index = 0;
            evt.type = type;
            m->pbEntry->count = 0;
            evt.key = key;
            evt.m = m;
            evt.vc = vc;
            r = EventMgr_Send(m->eventMgr, str_evPhonebookEntry, &evt, sPDIPropertyEventComposeFunc2);
            if (r != 0 && r != 3) {
                ret = 1;
                CDispatcher_SendError2Router(m->owner, msg_sendLastFailed);
            }
        }
    }
    return ret;
}
