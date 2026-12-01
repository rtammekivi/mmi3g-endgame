/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhoneCmd {
    int id;
    long type;
    char pad08[0x48 - 0x08];
    int flags;
};

struct sPhone {
    void *owner;
    char pad04[0x0c - 0x04];
    void *phone;
    char pad10[0xe0 - 0x10];
    int notOpen;
    char pade4[0xed0 - 0xe4];
    int diagState;
    char pated4[0xef4 - 0xed4];
    unsigned int diagOpened;
    void *sema;
    int sysResult;
    char *dest;
    char diagF04[22];
    char diagF1a[26];
    char diagF34[1];
    char padf35[0xf38 - 0xf35];
    int diagF38;
    char padf3c[0x1018 - 0xf3c];
    int paused;
};

struct DiagOpenData {
    struct sPhone *p;
    void *resp;
    unsigned int mode;
    void *strs;
};

extern const char res_ok[] __asm__("s_08326018");
extern const char res_diagNotAllowed[] __asm__("s_0832b62c");
extern const char res_systemError[] __asm__("s_0832b838");
extern const char msg_doNotOpen[] __asm__("s_0832c2dc");
extern const char msg_doPaused[] __asm__("s_0832c314");
extern const char msg_doAlreadyOpen[] __asm__("s_0832c348");
extern const char res_alreadyOpened[] __asm__("s_0832c390");
extern const char msg_doExecute[] __asm__("s_0832c3ac");
extern const char msg_doSemaWait[] __asm__("s_0832c3ec");
extern const char msg_doSysCall[] __asm__("s_0832c430");
extern const char res_aborted[] __asm__("s_0832c474");
extern const char msg_doResp[] __asm__("s_0832c488");
extern const char msg_doAborted[] __asm__("s_0832c4d0");
extern const char msg_doDiscarded[] __asm__("s_0832c51c");

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int CDispatcher_SendInfo2Router(void *owner, const char *msg) __asm__("FUN_08049084");
int GPhone_Execute(void *phone, struct sPhoneCmd *cmd, int id) __asm__("FUN_081591c8");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int sPhone_SendDiagOpenResp(struct sPhone *p, void *gcf, const char *result) __asm__("FUN_08134ae8");
int GCFStruct_FreeGCFStruct(void *gcf) __asm__("FUN_08047c2c");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");

void sPhone_GcfMsgMgr_Call_DiagOpenCB(void *arg, int status) __asm__("FUN_08135400");

void sPhone_GcfMsgMgr_Call_DiagOpenCB(void *arg, int status)
{
    struct DiagOpenData *d = arg;
    struct sPhoneCmd cmd;
    const char *result = res_ok;

    if (d == 0)
        return;
    if (d->p != 0) {
        if (status == 1) {
            if (d->p->notOpen != 0) {
                CDispatcher_SendError2Router(d->p->owner, msg_doNotOpen);
                result = res_diagNotAllowed;
            } else if (d->p->paused != 0) {
                CDispatcher_SendError2Router(d->p->owner, msg_doPaused);
                result = res_diagNotAllowed;
            } else if (d->p->diagOpened != 0) {
                CDispatcher_SendError2Router(d->p->owner, msg_doAlreadyOpen);
                result = res_alreadyOpened;
            } else {
                switch (d->p->diagOpened = d->mode) {
                case 1:
                    d->p->diagState = 2;
                    StarRec_PAL_memset(d->p->diagF1a, 0, sizeof(d->p->diagF1a));
                    StarRec_PAL_memset(d->p->diagF04, 0, sizeof(d->p->diagF04));
                    cmd.type = 79;
                    d->p->diagF38 = 0;
                    cmd.id = 0;
                    cmd.flags = status;
                    *(long *)&d->p->sysResult = 0;
                    if (GPhone_Execute(d->p->phone, &cmd, 0) != 0) {
                        CDispatcher_SendError2Router(d->p->owner, msg_doExecute);
                        result = res_systemError;
                    } else if (StarRec_PAL_SemaWait(d->p->sema) != 0) {
                        CDispatcher_SendError2Router(d->p->owner, msg_doSemaWait);
                        result = res_systemError;
                    } else if (d->p->sysResult == 2) {
                        CDispatcher_SendError2Router(d->p->owner, msg_doSysCall);
                        result = res_systemError;
                    } else
                        d->p->sysResult = 0;
                    break;
                case 2:
                    d->p->diagState = 2;
                    StarRec_PAL_memset(d->p->diagF34, 0, sizeof(d->p->diagF34));
                    cmd.type = 79;
                    d->p->diagF38 = 0;
                    cmd.id = 0;
                    cmd.flags = status;
                    d->p->sysResult = 0;
                    if (GPhone_Execute(d->p->phone, &cmd, 0) != 0)
                        CDispatcher_SendError2Router(d->p->owner, msg_doExecute);
                    else if (StarRec_PAL_SemaWait(d->p->sema) != 0)
                        CDispatcher_SendError2Router(d->p->owner, msg_doSemaWait);
                    else if (d->p->sysResult == 2)
                        CDispatcher_SendError2Router(d->p->owner, msg_doSysCall);
                    else
                        d->p->sysResult = 0;
                    result = res_ok;
                    break;
                default:
                    result = res_systemError;
                }
            }
            if (sPhone_SendDiagOpenResp(d->p, d->resp, result) != 1)
                d->resp = 0;
        } else if (status == 2) {
            if (sPhone_SendDiagOpenResp(d->p, d->resp, res_aborted) != 0)
                CDispatcher_SendError2Router(d->p->owner, msg_doResp);
            else
                d->resp = 0;
            CDispatcher_SendInfo2Router(d->p->owner, msg_doAborted);
        } else
            CDispatcher_SendInfo2Router(d->p->owner, msg_doDiscarded);
    }
    if (d->resp != 0)
        GCFStruct_FreeGCFStruct(d->resp);
    if (d->strs != 0)
        GCFStrArray_DeInit(&d->strs);
    internStarRec_PAL_free(d);
}
