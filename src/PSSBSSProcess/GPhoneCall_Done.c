/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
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

void GPhoneCall_Done(struct GPhoneCall *c, unsigned int status) __asm__("FUN_081a21e8");

void GPhoneCall_Done(struct GPhoneCall *c, unsigned int status)
{
    c->cb(c->ctx, status);
    c->req.code = 0;
}
