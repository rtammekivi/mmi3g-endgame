/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneFeat {
    unsigned int open : 1;
    unsigned int : 31;
    const unsigned char *flags;
    struct GPhoneSrv *srv;
};

int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetParam6(struct GPhoneSrv *s, int on) __asm__("FUN_0815ae14");
int GPhoneSrv_SetParam23(struct GPhoneSrv *s, int v) __asm__("FUN_0815b05c");

int GPhoneFeat_Apply(struct GPhoneFeat *f) __asm__("FUN_081a677c");

int GPhoneFeat_Apply(struct GPhoneFeat *f)
{
    unsigned short v = 0;
    if (GPhoneFlags_TestBit(f->flags, 3))
        GPhoneSrv_SetParam6(f->srv, 1);
    if (GPhoneFlags_TestBit(f->flags, 12))
        v = 1;
    if (GPhoneFlags_TestBit(f->flags, 13))
        v += 2;
    if (GPhoneFlags_TestBit(f->flags, 14))
        v += 4;
    if (GPhoneFlags_TestBit(f->flags, 17))
        v += 8;
    if (GPhoneFlags_TestBit(f->flags, 18))
        v += 16;
    if (GPhoneFlags_TestBit(f->flags, 15))
        v += 32;
    if (GPhoneFlags_TestBit(f->flags, 16))
        v += 64;
    if (GPhoneFlags_TestBit(f->flags, 19))
        v += 128;
    if (GPhoneFlags_TestBit(f->flags, 23))
        v += 256;
    GPhoneSrv_SetParam23(f->srv, v);
    return 0;
}
