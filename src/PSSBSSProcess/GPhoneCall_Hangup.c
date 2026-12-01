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
    char pad4c[0x74 - 0x34];
    int state;
};

extern char s_ath[] __asm__("s_0835a4dc");
extern char s_chld0[] __asm__("s_0835a4e4");
extern char s_chup[] __asm__("s_0835a4f0");

unsigned int GPhoneSrv_GetFeatures(struct GPhoneSrv *s) __asm__("FUN_0815b300");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneCall *c, unsigned int status), struct GPhoneCall *c) __asm__("FUN_081672e4");

void GPhoneCall_Hangup(struct GPhoneCall *c, unsigned int status) __asm__("FUN_081a225c");

void GPhoneCall_Hangup(struct GPhoneCall *p, unsigned int status0)
{
    register unsigned int status __asm__("r12") = status0;
    struct GPhoneCall *c = p;
    char *cmd = 0;
    unsigned int f = GPhoneSrv_GetFeatures(c->srv);

    if (c->state == 2 && status != 0) {
        c->cb(c->ctx, status);
        return;
    }
    switch (c->state) {
    case 0:
        if (GPhoneFlags_TestBit(c->flags, 19) == 0 || ((f >> 8) & 7) != 0) {
            cmd = s_chld0;
            c->state = 1;
            break;
        }
        goto hangup;
    case 1:
        if ((f & 0x30f8) != 0) {
        hangup:
            cmd = s_chup;
            if (GPhoneSrv_GetState(c->srv) != 2)
                cmd = s_ath;
        } else
            c->cb(c->ctx, status);
        c->state = 2;
        break;
    default:
        c->cb(c->ctx, status);
        break;
    }
    if (cmd != 0 && GPhoneJob_Start(c->job, cmd, c->delay, 0, c->timeout, GPhoneCall_Hangup, c) != 0)
        c->cb(c->ctx, status);
}
