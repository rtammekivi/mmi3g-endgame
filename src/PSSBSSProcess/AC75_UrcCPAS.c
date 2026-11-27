/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x250 - 0x1c];
    unsigned char flags[4];
    char pad254[0x1064 - 0x254];
    char atReq[4];
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneAtReq_Abort(void *r) __asm__("FUN_08167d94");

void AC75_UrcCPAS(struct AC75 *d, char **line, int *status) __asm__("FUN_0816c648");

void AC75_UrcCPAS(struct AC75 *d, char **line, int *status)
{
    int pas = 0;
    unsigned int i;

    GPhoneParse_UInt(line, status, &pas, 0);
    if (*status == 1 && GPhoneFlags_TestBit(d->flags, 19) == 0 && pas == 0)
        for (i = 1; i < 8; i++)
            GPhoneSrv_SetLineState(d->srv, i, 0);
    GPhoneAtReq_Abort(d->atReq);
}
