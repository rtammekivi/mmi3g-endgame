/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvLine {
    unsigned int state;
    char pad4[0x16c - 0x4];
};

struct GPhoneCallReq {
    int id;
    int code;
    unsigned short line;
};

struct GPhoneCall {
    struct GPhoneSrv *srv;
    unsigned char *flags;
    void *job;
    char cmd[12];
    unsigned int delay;
    unsigned int timeout;
    void (*cb)(void *ctx, unsigned int status);
    void *ctx;
    struct GPhoneCallReq req;
};

extern char s_ata[] __asm__("s_0835a4d4");
extern char s_chld0[] __asm__("s_0835a4e4");
extern char s_chup[] __asm__("s_0835a4f0");

unsigned int GPhoneSrv_GetFeatures(struct GPhoneSrv *s) __asm__("FUN_0815b300");
int GPhoneSrv_GetCalls(struct GPhoneSrv *d, struct GPhoneSrvLine **out) __asm__("FUN_0815b9e2");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SelectLine(struct GPhoneSrv *d, unsigned int sel) __asm__("FUN_0815bae8");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneCall *c, unsigned int status), struct GPhoneCall *c) __asm__("FUN_081672e4");
void GPhoneCall_Done(struct GPhoneCall *c, unsigned int status) __asm__("FUN_081a21e8");

void GPhoneCall_AnswerDone(struct GPhoneCall *c, unsigned int status) __asm__("FUN_081a20ac");

void GPhoneCall_AnswerDone(struct GPhoneCall *p, unsigned int status)
{
    struct GPhoneCall *c = p;
    unsigned int f = GPhoneSrv_GetFeatures(c->srv);
    struct GPhoneSrvLine *lines;
    char *cmd;

    GPhoneSrv_GetCalls(c->srv, &lines);
    if (status != 0) {
        switch (c->req.code) {
        case 15:
            if (c->req.line != 0 && (int)(~f & 7) > 1 && lines[c->req.line - 1].state == 6
                && GPhoneFlags_TestBit(c->flags, 17) != 0 && GPhoneFlags_TestBit(c->flags, 12) != 0)
                cmd = s_chld0;
            else
                cmd = s_chup;
            if (GPhoneJob_Start(c->job, cmd, c->delay, 0, c->timeout, GPhoneCall_Done, c) != 0)
                c->cb(c->ctx, status);
            break;
        case 34:
            if ((int)(((f >> 7) & 1) + ((f >> 11) & 1)) > 0) {
                if (GPhoneJob_Start(c->job, s_ata, c->delay, 0, c->timeout, GPhoneCall_Done, c) != 0)
                    c->cb(c->ctx, status);
            } else
                c->cb(c->ctx, status);
            break;
        default:
            c->cb(c->ctx, status);
            break;
        }
    } else {
        if (c->req.code == 15) {
            if ((f >> 7) % 2)
                GPhoneSrv_SelectLine(c->srv, 7);
            else if (c->req.line != 0 && lines[c->req.line - 1].state == 7)
                GPhoneSrv_SelectLine(c->srv, 7);
        } else if (c->req.code == 31)
            GPhoneSrv_SelectLine(c->srv, 7);
        c->cb(c->ctx, status);
    }
    c->req.code = 0;
}
