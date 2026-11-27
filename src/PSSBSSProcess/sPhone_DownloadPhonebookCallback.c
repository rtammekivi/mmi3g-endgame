/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfMsg {
    int type;
};

struct sPhonePbDownloadCmd {
    int id;
    int type;
    union {
        struct {
            int book;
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
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int ResponseMgr_Add(void *mgr, void *resp, int *id) __asm__("FUN_0813ee0c");
int ResponseMgr_Remove(void *mgr, void *resp) __asm__("FUN_0813efc4");
int GPhone_Execute(void *phone, struct sPhonePbDownloadCmd *cmd, int id) __asm__("FUN_081591c8");
int sPhone_DownloadPhonebookCallback(void *handle, struct GcfMsg *msg) __asm__("FUN_08133e28");

extern const char res_ok[] __asm__("s_08318f6c");
extern const char msg_dpInvalid[] __asm__("s_0832ab9c");
extern const char msg_dpType[] __asm__("s_0832abd4");
extern const char msg_dpRespHeader[] __asm__("s_0832ac10");
extern const char id_phonebook[] __asm__("s_0832a860");
extern const char msg_dpGetBook[] __asm__("s_0832ac5c");
extern const char res_paramError[] __asm__("s_08319054");
extern const char msg_dpNotOpen[] __asm__("s_0832acac");
extern const char res_notOpen[] __asm__("s_083190a0");
extern const char msg_dpPaused[] __asm__("s_0832ace4");
extern const char res_notAllowed[] __asm__("s_083190e0");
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
extern const char msg_dpBadBook[] __asm__("s_0832ad18");
extern const char msg_dpRespAdd[] __asm__("s_0832ad54");
extern const char msg_dpExecute[] __asm__("s_0832ad94");
extern const char id_result[] __asm__("s_08318674");
extern const char msg_dpResp[] __asm__("s_0832add4");

int sPhone_DownloadPhonebookCallback(void *handle, struct GcfMsg *msg)
{
    int err = 0;
    struct sPhonePbDownloadCmd cmd;
    const char *result = res_ok;
    void *resp = 0;
    const char *book = 0;
    int respId = 0;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        if (msg == 0) {
            CDispatcher_SendError2Router(p->owner, msg_dpInvalid);
            err = 1;
        } else if (msg->type != 1) {
            CDispatcher_SendError2Router(p->owner, msg_dpType);
            err = 1;
        } else {
            cmd.type = 85;
            cmd.id = 0;
            cmd.flags = 0;
            if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dpRespHeader);
                err = 1;
            } else if (GCFStruct_GetIdentifier(msg, id_phonebook, &book) != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dpGetBook);
                result = res_paramError;
            } else if (p->notOpen != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dpNotOpen);
                result = res_notOpen;
            } else if (p->paused != 0) {
                CDispatcher_SendError2Router(p->owner, msg_dpPaused);
                result = res_notAllowed;
            } else {
                if (StarRec_PAL_strcmp(book, pb_sm) == 0)
                    cmd.u.p.book = 0;
                else if (StarRec_PAL_strcmp(book, pb_me) == 0)
                    cmd.u.p.book = 1;
                else if (StarRec_PAL_strcmp(book, pb_ld) == 0)
                    cmd.u.p.book = 2;
                else if (StarRec_PAL_strcmp(book, pb_dc) == 0)
                    cmd.u.p.book = 3;
                else if (StarRec_PAL_strcmp(book, pb_mc) == 0)
                    cmd.u.p.book = 4;
                else if (StarRec_PAL_strcmp(book, pb_rc) == 0)
                    cmd.u.p.book = 5;
                else if (StarRec_PAL_strcmp(book, pb_mt) == 0)
                    cmd.u.p.book = 6;
                else if (StarRec_PAL_strcmp(book, pb_on) == 0)
                    cmd.u.p.book = 7;
                else if (StarRec_PAL_strcmp(book, pb_fd) == 0)
                    cmd.u.p.book = 8;
                else if (StarRec_PAL_strcmp(book, pb_en) == 0)
                    cmd.u.p.book = 9;
                else if (StarRec_PAL_strcmp(book, pb_ta) == 0)
                    cmd.u.p.book = 10;
                else if (StarRec_PAL_strcmp(book, pb_ap) == 0)
                    cmd.u.p.book = 11;
                else {
                    CDispatcher_SendError2Router(p->owner, msg_dpBadBook);
                    result = res_paramError;
                }
                if (StarRec_PAL_strcmp(result, res_ok) == 0) {
                    if (ResponseMgr_Add(p->respMgr, resp, &respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_dpRespAdd);
                        err = 1;
                    } else if (GPhone_Execute(p->phone, &cmd, respId) != 0) {
                        CDispatcher_SendError2Router(p->owner, msg_dpExecute);
                        ResponseMgr_Remove(p->respMgr, resp);
                        err = 1;
                    }
                }
            }
            if (err != 0) {
                if (resp != 0)
                    GCFStruct_FreeGCFStruct(resp);
            } else if (StarRec_PAL_strcmp(result, res_ok) != 0) {
                if (sPhone_SendGCFResp(p, resp, id_result, result) != 0) {
                    CDispatcher_SendError2Router(p->owner, msg_dpResp);
                    GCFStruct_FreeGCFStruct(resp);
                    err = 1;
                }
            }
        }
    }
    return err;
}
