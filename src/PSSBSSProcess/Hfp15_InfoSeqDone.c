/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15 {
    void *phone;
    void *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x58c - 0x94];
    char ind[0x6b0 - 0x58c];
    char clcc[0x6fc - 0x6b0];
    char f6fc[0x774 - 0x6fc];
    char creg[0x7ac - 0x774];
    char csq[0x898 - 0x7ac];
    char f898[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
void FUN_081a414c(void *p) __asm__("FUN_081a414c");

void Hfp15_InfoSeqDone(struct Hfp15 *h) __asm__("FUN_0818b540");

void Hfp15_InfoSeqDone(struct Hfp15 *h)
{
    GPhoneInd_AtStart(h->ind);
    FUN_081a240c(h->clcc);
    GPhoneFlags_SetBit(h->flags, 26, 1);
    FUN_081a2c94(h->f6fc);
    FUN_081a34c0(h->creg);
    FUN_081a3788(h->csq);
    FUN_081a414c(h->f898);
}
