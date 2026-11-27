/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct SmsPdu;

struct GPhoneReq {
    int id;
    int code;
    struct SmsPdu *arg;
};

struct PscAtJob {
    int state;
    char *cmd;
    void (*cb)(void *d, unsigned int status);
};

struct Psc {
    void *phone;
    struct GPhoneSrv *srv;
    int ch;
    struct GPhoneReq req;
    char pad18[0x39c - 0x18];
    struct PscAtJob job;
};

extern const char s_ctrlz[] __asm__("d_08357c70+4");
extern const char s_esc[] __asm__("d_08357c70+8");

int SmsPdu_ToHex(struct SmsPdu *pdu, char *out, unsigned int size) __asm__("FUN_0815a048");
int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");

void Psc_UrcPrompt(struct Psc *d, char **p, int *status) __asm__("FUN_08185a5c");

void Psc_UrcPrompt(struct Psc *d, char **p, int *status)
{
    struct GPhoneReq *req = &d->req;
    char buf[353];

    if (d->job.state == 3) {
        switch (req->code) {
        case 61:
        case 63:
            SmsPdu_ToHex(req->arg, buf, sizeof buf);
            GPhoneSrv_Write(d->srv, buf, d->ch);
            GPhoneSrv_Write(d->srv, s_ctrlz, d->ch);
            return;
        }
    }
    GPhoneSrv_Write(d->srv, s_esc, d->ch);
}
