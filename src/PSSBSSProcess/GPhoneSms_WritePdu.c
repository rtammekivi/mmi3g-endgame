/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneJob;
struct SmsPdu;

struct GPhoneSmsReq {
    int id;
    int code;
    struct SmsPdu *send;
    struct SmsPdu *write;
};

struct GPhoneSms {
    char pad00[0x1c];
    struct GPhoneSrv *srv;
    char tl[0x3c - 0x20];
    void *job;
    void *job2;
    char ownJob[32];
    int ch;
    char pad68[0x130 - 0x68];
    struct GPhoneSmsReq *req;
};

extern const char s_ESC[] __asm__("s_0835ac24");
extern const char s_CTRLZ[] __asm__("s_0835ac28");

int SmsPdu_ToHex(struct SmsPdu *pdu, char *out, unsigned int size) __asm__("FUN_0815a048");
int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");
int GPhoneTask_GetCurrent(void *l, struct GPhoneJob **out) __asm__("FUN_08163820");
int GPhoneJob_Start(void *j, const char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void *cb,
                    void *ctx) __asm__("FUN_081672e4");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");

void GPhoneSms_WritePdu(struct GPhoneSms *s) __asm__("FUN_081a7390");

void GPhoneSms_WritePdu(struct GPhoneSms *s)
{
    struct GPhoneSmsReq *req = s->req;
    char buf[0x161];
    struct GPhoneJob *cur;
    struct SmsPdu *pdu;
    register int abort __asm__("r11") = 0;

    GPhoneTask_GetCurrent(s->tl, &cur);
    if (GPhoneJob_GetState(s->job) != 3) {
        if (cur != 0)
            goto fail;
        if (GPhoneJob_GetState(s->ownJob) != 0)
            goto fail;
        if (GPhoneJob_Start(s->ownJob, s_ESC, 5000, 0, 1000, (void *)abort, (void *)abort) != 0)
            goto fail;
    } else {
        switch (req->code) {
        case 61:
            pdu = req->send;
            break;
        case 63:
            pdu = req->write;
            break;
        default:
            goto fail;
        }
        SmsPdu_ToHex(pdu, buf, sizeof buf);
        GPhoneSrv_Write(s->srv, buf, s->ch);
        GPhoneSrv_Write(s->srv, s_CTRLZ, s->ch);
    }
    goto out;
fail:
    abort = 1;
out:
    if (abort)
        GPhoneSrv_Write(s->srv, s_ESC, s->ch);
}
