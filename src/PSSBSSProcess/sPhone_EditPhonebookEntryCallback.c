/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhonePbEntry {
    int index;
    char name[161];
    char number[41];
    char padce[0xd0 - 0xce];
    int numberType;
    long fd4;
    int book;
};

struct sPhonePbEntryEditCmd {
    int id;
    int type;
    union {
        struct {
            struct sPhonePbEntry *entry;
        } p;
        char *str[16];
    } u;
    int flags;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe0 - 0x10];
    int notOpen;
    char pade4[0xc54 - 0xe4];
    void *respMgr;
    char padc58[0x1018 - 0xc58];
    int paused;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int GCFStruct_CreateRespHeader(void *req, void **resp) __asm__("FUN_080489a0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
int GCFStruct_GetString(void *gcf, const char *key, const char **value) __asm__("FUN_08048268");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhonePbEntryEditCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_EditPhonebookEntryCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_0813a670");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_eeInvalid[] __asm__("s_08330404");
extern const char msg_eeType[] __asm__("s_0833043c");
extern const char msg_eeRespHeader[] __asm__("s_08330478");
extern const char id_index[] __asm__("s_08319370");
extern const char msg_eeGetIndex[] __asm__("s_083304c4");
extern const char id_name[] __asm__("s_0831dcd4");
extern const char msg_eeGetName[] __asm__("s_08330510");
extern const char id_number[] __asm__("s_08319010");
extern const char msg_eeGetNumber[] __asm__("s_08330558");
extern const char id_numberType[] __asm__("s_08320150");
extern const char msg_eeGetNumberType[] __asm__("s_083305a4");
extern const char id_category[] __asm__("s_0832e2e4");
extern const char msg_eeGetCategory[] __asm__("s_083305f4");
extern const char id_phonebook[] __asm__("s_0832a860");
extern const char msg_eeGetBook[] __asm__("s_08330644");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_eeNotOpen[] __asm__("s_08330694");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_eePaused[] __asm__("s_083306cc");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_eeAlloc[] __asm__("s_08330700");
extern const char msg_eeCopy[] __asm__("s_08330744");
extern const char pb_sm[] __asm__("s_08325154");
extern const char pb_me[] __asm__("s_08325160");
extern const char pb_ld[] __asm__("s_0832516c");
extern const char pb_dc[] __asm__("s_08325178");
extern const char pb_mc[] __asm__("s_08325184");
extern const char pb_rc[] __asm__("s_08325190");
extern const char pb_mt[] __asm__("s_0832519c");
extern const char pb_on[] __asm__("s_083251a8");
extern const char pb_fd[] __asm__("s_083251b4");
extern const char pb_en[] __asm__("s_083251c0");
extern const char pb_ta[] __asm__("s_083251cc");
extern const char pb_ap[] __asm__("s_083251d8");
extern const char msg_eeBadBook[] __asm__("s_08330780");
extern const char msg_eeRespAdd[] __asm__("s_083307c0");
extern const char msg_eeExecute[] __asm__("s_08330800");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_eeResp[] __asm__("s_08330840");

int sPhone_EditPhonebookEntryCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhonePbEntryEditCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    int respId = 0;
    const char *book = 0;
    int *index = 0;
    const char *name = 0;
    const char *number = 0;
    const char *category = 0;
    int *numberType = 0;
    struct sPhonePbEntry *entry = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_eeInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_eeType);
            err = 1;
        } else {
            cmd.type = 40;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eeRespHeader);
                err = 1;
            } else if (GCFStruct_GetInteger(msg, id_index, &index) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eeGetIndex);
                result = res_paramError;
            } else if (GCFStruct_GetString(msg, id_name, &name) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eeGetName);
                result = res_paramError;
            } else if (GCFStruct_GetString(msg, id_number, &number) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eeGetNumber);
                result = res_paramError;
            } else if (GCFStruct_GetInteger(msg, id_numberType, &numberType) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eeGetNumberType);
                result = res_paramError;
            } else if (GCFStruct_GetIdentifier(msg, id_category, &category) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eeGetCategory);
                result = res_paramError;
            } else if (GCFStruct_GetIdentifier(msg, id_phonebook, &book) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eeGetBook);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eeNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_eePaused);
                result = res_notAllowed;
            } else {
                entry = internStarRec_PAL_calloc(1, sizeof(struct sPhonePbEntry));
                if (entry == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_eeAlloc);
                    err = 1;
                } else {
                    entry->fd4 = 0;
                    entry->index = *index;
                    entry->numberType = *numberType;
                    if (StarRec_PAL_strncpy(entry->name, name, sizeof(entry->name)) == 0
                        || StarRec_PAL_strncpy(entry->number, number, sizeof(entry->number)) == 0) {
                        CDispatcher_SendError2Router(p->owner, msg_eeCopy);
                        err = 1;
                    } else if (StarRec_PAL_strcmp(book, pb_sm) == 0)
                        entry->book = 0;
                    else if (StarRec_PAL_strcmp(book, pb_me) == 0)
                        entry->book = 1;
                    else if (StarRec_PAL_strcmp(book, pb_ld) == 0)
                        entry->book = 2;
                    else if (StarRec_PAL_strcmp(book, pb_dc) == 0)
                        entry->book = 3;
                    else if (StarRec_PAL_strcmp(book, pb_mc) == 0)
                        entry->book = 4;
                    else if (StarRec_PAL_strcmp(book, pb_rc) == 0)
                        entry->book = 5;
                    else if (StarRec_PAL_strcmp(book, pb_mt) == 0)
                        entry->book = 6;
                    else if (StarRec_PAL_strcmp(book, pb_on) == 0)
                        entry->book = 7;
                    else if (StarRec_PAL_strcmp(book, pb_fd) == 0)
                        entry->book = 8;
                    else if (StarRec_PAL_strcmp(book, pb_en) == 0)
                        entry->book = 9;
                    else if (StarRec_PAL_strcmp(book, pb_ta) == 0)
                        entry->book = 10;
                    else if (StarRec_PAL_strcmp(book, pb_ap) == 0)
                        entry->book = 11;
                    else {
                        CDispatcher_SendError2Router(p->owner, msg_eeBadBook);
                        result = res_paramError;
                    }
                    if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                        cmd.u.p.entry = entry;
                        if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_eeRespAdd);
                            err = 1;
                        } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_eeExecute);
                            ResponseMgr_Remove(p->respMgr, resp);
                            err = 1;
                        }
                    }
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
                if (entry != 0)
                    internStarRec_PAL_free(entry);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_eeResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
