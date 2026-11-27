/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneCall {
    struct GPhoneSrv *srv;
    unsigned char *flags;
    void *job;
    char cmd[16];
};

extern const char s_ATCHLD[] __asm__("s_0835a4bc");

char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");

int GPhoneCall_Init(struct GPhoneCall *c, struct GPhoneSrv *srv, void *job, unsigned char *flags) __asm__("FUN_081a1c74");

int GPhoneCall_Init(struct GPhoneCall *c, struct GPhoneSrv *srv, void *job, unsigned char *flags)
{
    c->srv = srv;
    c->job = job;
    c->flags = flags;
    StarRec_PAL_strcpy(c->cmd, s_ATCHLD);
    return 0;
}
