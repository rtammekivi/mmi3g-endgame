/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhonePbReadCmd {
    int id;
    int type;
    union {
        struct {
            int book;
            int first;
            int last;
            void *entries;
            int count;
        } r;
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
int GCFStruct_CreateRespHeader(void *req, struct GcfResp **resp) __asm__("FUN_080489a0");
int GCFStruct_GetIdentifier(void *gcf, const char *key, const char **value) __asm__("FUN_08048620");
int GCFStruct_GetInteger(void *gcf, const char *key, int **value) __asm__("FUN_08048fc0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStruct_InitListFV(void **list, const char *name) __asm__("FUN_08048738");
int GCFStruct_FreeFV(void *list) __asm__("FUN_080484b4");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhonePbReadCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_SendReadPhonebookEntryResp(struct sPhone *p, void *gcf, void *fv1, void *fv2, void *fv3, void *fv4,
                                      void *fv5, const char *result) __asm__("FUN_0812a0c8");
int sPhone_ReadPhonebookEntryCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_081339e8");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_reInvalid[] __asm__("s_0832a7a0");
extern const char msg_reType[] __asm__("s_0832a7d8");
extern const char msg_reRespHeader[] __asm__("s_0832a814");
extern const char id_phonebook[] __asm__("s_0832a860");
extern const char msg_reGetBook[] __asm__("s_0832a86c");
extern const char id_firstIndex[] __asm__("s_083226c8");
extern const char msg_reGetFirst[] __asm__("s_0832a8bc");
extern const char id_lastIndex[] __asm__("s_083226d4");
extern const char msg_reGetLast[] __asm__("s_0832a90c");
extern const char msg_reNotOpen[] __asm__("s_0832a95c");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_rePaused[] __asm__("s_0832a994");
extern const char res_notAllowed[] __asm__("s_083190e0");
extern const char msg_reRange[] __asm__("s_0832a9c8");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_reAlloc[] __asm__("s_0832aa08");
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
extern const char msg_reBadBook[] __asm__("s_0832aa4c");
extern const char msg_reRespAdd[] __asm__("s_0832aa8c");
extern const char msg_reExecute[] __asm__("s_0832aacc");
extern const char id_indexList[] __asm__("s_0832426c");
extern const char id_numberList[] __asm__("s_08318768");
extern const char id_numberTypeList[] __asm__("s_08318774");
extern const char id_categoryList[] __asm__("s_08324278");
extern const char id_nameList[] __asm__("s_0831e910");
extern const char msg_reInitList[] __asm__("s_0832ab0c");
extern const char msg_reResp[] __asm__("s_0832ab50");

int sPhone_ReadPhonebookEntryCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhonePbReadCmd cmd;
    int respId;
    void *indexList;
    void *numberList;
    void *numberTypeList;
    void *categoryList;
    void *nameList;
    struct GcfResp *resp;
    const char *book;
    int *first;
    int *last;
    const char *result;
    struct sPhone *p;
    int n;

    respId = 0;
    indexList = 0;
    numberList = 0;
    numberTypeList = 0;
    categoryList = 0;
    result = res_ok;
    resp = 0;
    book = 0;
    first = 0;
    last = 0;
    nameList = 0;
    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_reInvalid);
            goto fail;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_reType);
fail:
            err = 1;
        } else {
            cmd.type = 41;
            cmd.id = 0;
            cmd.u.r.entries = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_reRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_phonebook, &book) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_reGetBook);
                result = res_paramError;
            } else if (GCFStruct_GetInteger(msg, id_firstIndex, &first) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_reGetFirst);
                result = res_paramError;
            } else if (GCFStruct_GetInteger(msg, id_lastIndex, &last) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_reGetLast);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_reNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_rePaused);
                result = res_notAllowed;
            } else if (*first < 0 || *last < 0 || (n = *last - *first) < 0) {
                CDispatcher_SendError2Router(p->owner, msg_reRange);
                result = res_paramError;
            } else {
                cmd.u.r.entries = internStarRec_PAL_calloc(n + 1, 0xdc);
                if (cmd.u.r.entries == 0) {
                    CDispatcher_SendError2Router(p->owner, msg_reAlloc);
                    err = 1;
                } else {
                    cmd.u.r.first = *first;
                    cmd.u.r.last = *last;
                    cmd.u.r.count = *last - *first + 1;
                    if (StarRec_PAL_strcmp(book, pb_sm) == 0)
                        cmd.u.r.book = 0;
                    else if (StarRec_PAL_strcmp(book, pb_me) == 0)
                        cmd.u.r.book = 1;
                    else if (StarRec_PAL_strcmp(book, pb_ld) == 0)
                        cmd.u.r.book = 2;
                    else if (StarRec_PAL_strcmp(book, pb_dc) == 0)
                        cmd.u.r.book = 3;
                    else if (StarRec_PAL_strcmp(book, pb_mc) == 0)
                        cmd.u.r.book = 4;
                    else if (StarRec_PAL_strcmp(book, pb_rc) == 0)
                        cmd.u.r.book = 5;
                    else if (StarRec_PAL_strcmp(book, pb_mt) == 0)
                        cmd.u.r.book = 6;
                    else if (StarRec_PAL_strcmp(book, pb_on) == 0)
                        cmd.u.r.book = 7;
                    else if (StarRec_PAL_strcmp(book, pb_fd) == 0)
                        cmd.u.r.book = 8;
                    else if (StarRec_PAL_strcmp(book, pb_en) == 0)
                        cmd.u.r.book = 9;
                    else if (StarRec_PAL_strcmp(book, pb_ta) == 0)
                        cmd.u.r.book = 10;
                    else if (StarRec_PAL_strcmp(book, pb_ap) == 0)
                        cmd.u.r.book = 11;
                    else {
                        CDispatcher_SendError2Router(p->owner, msg_reBadBook);
                        result = res_paramError;
                    }
                    if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                        if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_reRespAdd);
                            err = 1;
                        } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                            CDispatcher_SendError2Router(p->owner, msg_reExecute);
                            ResponseMgr_Remove(p->respMgr, resp);
                            err = 1;
                        }
                    }
                }
            }
            if (err != 0) {
                if (cmd.u.r.entries != 0) {
                    internStarRec_PAL_free(cmd.u.r.entries);
                    cmd.u.r.entries = 0;
                }
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (GCFStruct_InitListFV(&indexList, id_indexList) != 0
                    || GCFStruct_InitListFV(&numberList, id_numberList) != 0
                    || GCFStruct_InitListFV(&numberTypeList, id_numberTypeList) != 0
                    || GCFStruct_InitListFV(&categoryList, id_categoryList) != 0
                    || GCFStruct_InitListFV(&nameList, id_nameList) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_reInitList);
                    goto fail;
                } else if (sPhone_SendReadPhonebookEntryResp(p, resp, indexList, numberList, numberTypeList,
                                                             categoryList, nameList, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_reResp);
                    __asm__ volatile ("");
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                    GCFStruct_FreeFV(indexList);
                    GCFStruct_FreeFV(numberList);
                    GCFStruct_FreeFV(numberTypeList);
                    GCFStruct_FreeFV(categoryList);
                    GCFStruct_FreeFV(nameList);
                }
            }
        }
    }
    return err;
}
