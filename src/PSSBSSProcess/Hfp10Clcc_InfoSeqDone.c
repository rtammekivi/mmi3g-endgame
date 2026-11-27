/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10Clcc {
    void *phone;
    void *srv;
    char pad8[0x3b4 - 0x8];
    char cbc[0x464 - 0x3b4];
    char ind[0x588 - 0x464];
    char clcc[0x88c - 0x588];
    char f88c[0x904 - 0x88c];
    char creg[0x93c - 0x904];
    char csq[0xa28 - 0x93c];
    char fa28[4];
};

int FUN_081a68e4(void *r) __asm__("FUN_081a68e4");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
void FUN_081a414c(void *p) __asm__("FUN_081a414c");

void Hfp10Clcc_InfoSeqDone(struct Hfp10Clcc *h, int err) __asm__("FUN_08196714");

void Hfp10Clcc_InfoSeqDone(struct Hfp10Clcc *h, int err)
{
    FUN_081a68e4(h->cbc);
    GPhoneInd_AtStart(h->ind);
    FUN_081a240c(h->clcc);
    FUN_081a2c94(h->f88c);
    FUN_081a34c0(h->creg);
    FUN_081a3788(h->csq);
    FUN_081a414c(h->fa28);
}
