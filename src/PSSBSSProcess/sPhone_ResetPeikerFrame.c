/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    char pad0[0xc94];
    char frame[0x210];
    char padea4[0xeb4 - 0xea4];
    int frameLen;
    int framePos;
    int fieldEbc;
    char inFrame;
    int fieldEc4;
    int fieldEc8;
    int fieldEcc;
};

void *StarRec_PAL_memset(void *d, int c, unsigned n) __asm__("FUN_08047174");
void sPhone_ResetPeikerFrame(struct sPhone *p) __asm__("FUN_081202f8");

void sPhone_ResetPeikerFrame(struct sPhone *p)
{
    p->frameLen = 0;
    p->framePos = 0;
    p->fieldEbc = 0;
    p->inFrame = 0;
    p->fieldEc8 = 0;
    p->fieldEc4 = 0;
    p->fieldEcc = 0;
    StarRec_PAL_memset(p->frame, 0, sizeof(p->frame));
}
