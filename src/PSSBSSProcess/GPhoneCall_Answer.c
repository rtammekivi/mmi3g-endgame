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

int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneCall *c, unsigned int status), struct GPhoneCall *c) __asm__("FUN_081672e4");
void GPhoneCall_AnswerDone(struct GPhoneCall *c, unsigned int status) __asm__("FUN_081a20ac");

void GPhoneCall_Answer(struct GPhoneCall *c, unsigned int status) __asm__("FUN_081a2208");

void GPhoneCall_Answer(struct GPhoneCall *c, unsigned int status)
{
    if (status != 0)
        c->cb(c->ctx, status);
    else if (GPhoneJob_Start(c->job, s_ata, c->delay, 0, c->timeout, GPhoneCall_AnswerDone, c) != 0)
        c->cb(c->ctx, 0);
}
