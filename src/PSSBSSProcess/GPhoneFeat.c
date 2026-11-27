/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct GPhoneSrv;

struct GPhoneFeat {
    unsigned int open : 1;
    unsigned int : 31;
    const unsigned char *flags;
    struct GPhoneSrv *srv;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int GPhoneFeat_Init(struct GPhoneFeat *f, const unsigned char *flags, struct GPhoneSrv *srv) __asm__("FUN_081a6708");
int GPhoneFeat_DeInit(struct GPhoneFeat *f) __asm__("FUN_081a6754");

int GPhoneFeat_Init(struct GPhoneFeat *f, const unsigned char *flags, struct GPhoneSrv *srv)
{
    int ret = 0;
    if (f->open)
        ret = -100;
    else {
        StarRec_PAL_memset(f, 0, sizeof *f);
        f->flags = flags;
        f->srv = srv;
        f->open = 1;
    }
    return ret;
}

int GPhoneFeat_DeInit(struct GPhoneFeat *f)
{
    int ret = 0;
    if (!f->open)
        ret = -100;
    else
        f->open = 0;
    return ret;
}
