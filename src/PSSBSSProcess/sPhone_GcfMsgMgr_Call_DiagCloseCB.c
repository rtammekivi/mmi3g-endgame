/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneCmd {
    int id;
    int type;
    char pad08[0x48 - 0x08];
    int flags;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe0 - 0x10];
    int notOpen;
    char pade4[0xef4 - 0xe4];
    unsigned int diagOpened;
    void *sema;
    int sysResult;
    char *dest;
    char padf04[0xf90 - 0xf04];
    void *eventMgr;
    char padf94[0x1018 - 0xf94];
    int paused;
};

struct DiagCloseData {
    struct sPhone *p;
    void *resp;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
int sPhone_SendGCFResp(void *p, void *gcf, const char *ident, const char *value) __asm__("FUN_081211c8");
int EventMgr_RegisterEvent(void *mgr, const char *ev, const char *dest) __asm__("FUN_080476ec");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void sPhone_GcfMsgMgr_Call_DiagCloseCB(void *arg, int status) __asm__("FUN_08136084");

extern const char res_ok[] __asm__("s_08326018");
extern const char msg_dcNotOpen[] __asm__("s_0832c978");
extern const char msg_dcPaused[] __asm__("s_0832c9b0");
extern const char res_diagNotAllowed[] __asm__("s_0832b62c");
extern const char msg_dcExecute[] __asm__("s_0832c9e4");
extern const char msg_dcSemaWait[] __asm__("s_0832ca24");
extern const char msg_dcSysCall[] __asm__("s_0832ca68");
extern const char msg_dcDiagNotOpen[] __asm__("s_0832caa8");
extern const char res_diagNotOpen[] __asm__("s_0832c870");
extern const char res_systemError[] __asm__("s_0832b838");
extern const char id_result[] __asm__("s_08318674");
extern const char res_aborted[] __asm__("s_0832c474");
extern const char msg_dcResp[] __asm__("s_0832caec");
extern const char msg_dcAborted[] __asm__("s_0832cb34");
extern const char msg_dcDiscarded[] __asm__("s_0832cb80");
extern const char ev_diagClosed[] __asm__("s_08321a08");
extern const char msg_dcDeRegister[] __asm__("s_0832cbd0");

void sPhone_GcfMsgMgr_Call_DiagCloseCB(void *arg, int status)
{
    struct DiagCloseData *d = arg;
    struct sPhoneCmd cmd;
    const char *result = res_ok;
    int r = 0;

    if (d == 0)
        return;
    if (d->p != 0) {
        if (status == 1) {
            if (d->p->notOpen != 0) {
                CDispatcher_SendError2Router(d->p->owner, msg_dcNotOpen);
                result = res_diagNotAllowed;
            } else if (d->p->paused != 0) {
                CDispatcher_SendError2Router(d->p->owner, msg_dcPaused);
                result = res_diagNotAllowed;
            } else {
                switch (d->p->diagOpened) {
                case 1:
                case 2:
                    cmd.type = 84;
                    d->p->sysResult = 0;
                    cmd.flags = status;
                    cmd.id = 0;
                    if (GPhone_Execute(d->p->phone, &cmd, 0) != 0) {
                        CDispatcher_SendError2Router(d->p->owner, msg_dcExecute);
                        result = res_systemError;
                    } else if (StarRec_PAL_SemaWait(d->p->sema) != 0) {
                        CDispatcher_SendError2Router(d->p->owner, msg_dcSemaWait);
                        result = res_systemError;
                    } else if (d->p->sysResult == 2) {
                        CDispatcher_SendError2Router(d->p->owner, msg_dcSysCall);
                        result = res_systemError;
                    } else
                        d->p->diagOpened = 0;
                    break;
                case 0:
                    CDispatcher_SendError2Router(d->p->owner, msg_dcDiagNotOpen);
                    result = res_diagNotOpen;
                    break;
                default:
                    result = res_systemError;
                }
            }
            if (sPhone_SendGCFResp(d->p, d->resp, id_result, result) != 1)
                d->resp = 0;
        } else if (status == 2) {
            if (sPhone_SendGCFResp(d->p, d->resp, id_result, res_aborted) != 0)
                CDispatcher_SendError2Router(d->p->owner, msg_dcResp);
            else
                d->resp = 0;
            CDispatcher_SendInfo2Router(d->p->owner, msg_dcAborted);
        } else
            CDispatcher_SendInfo2Router(d->p->owner, msg_dcDiscarded);
    }
    r = EventMgr_RegisterEvent(d->p->eventMgr, ev_diagClosed, d->p->dest);
    if (r != 0 && r != 3 && r != 4)
        CDispatcher_SendError2Router(d->p->owner, msg_dcDeRegister);
    if (d->resp != 0)
        GCFStruct_FreeGCFStruct(d->resp);
    if (d->p->dest != 0) {
        internStarRec_PAL_free(d->p->dest);
        d->p->dest = 0;
    }
    internStarRec_PAL_free(d);
}
