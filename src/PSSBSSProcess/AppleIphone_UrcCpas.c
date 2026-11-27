/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AppleIphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x8c4 - 0x8];
    char atReq[4];
};

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneAtReq_Abort(void *r) __asm__("FUN_08167d94");

void AppleIphone_UrcCpas(struct AppleIphone *h, char **line, int *status) __asm__("FUN_0819dd54");

void AppleIphone_UrcCpas(struct AppleIphone *h, char **line, int *status)
{
    int pas = 0;
    unsigned int i;

    GPhoneParse_UInt(line, status, &pas, 0);
    if (*status == 1 && pas == 0)
        for (i = 1; i < 8; i++)
            GPhoneSrv_SetLineState(h->srv, i, 0);
    GPhoneAtReq_Abort(h->atReq);
}
