/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
};

int GPhoneSrv_SendParam(struct GPhoneSrv *s, struct GPhoneParam *p) __asm__("FUN_0815b2b0");
void AC75_GetParam(struct AC75 *d, unsigned int type, struct GPhoneParam *p) __asm__("FUN_0816813c");

void AC75_SendParam(struct AC75 *d, unsigned int type) __asm__("FUN_081681f0");

void AC75_SendParam(struct AC75 *d, unsigned int type)
{
    struct GPhoneParam p;

    AC75_GetParam(d, type, &p);
    if (p.type <= 32)
        GPhoneSrv_SendParam(d->srv, &p);
}
