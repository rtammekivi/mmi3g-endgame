/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotV3Hfp {
    void *phone;
    void *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x380 - 0x94];
    char ind[0x600 - 0x380];
    char f600[0x6b8 - 0x600];
    char f6b8[0x7e0 - 0x6b8];
    char f7e0[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
void FUN_081a414c(void *p) __asm__("FUN_081a414c");

void MotV3Hfp_InfoSeqDone(struct MotV3Hfp *h) __asm__("FUN_0818e2f8");

void MotV3Hfp_InfoSeqDone(struct MotV3Hfp *h)
{
    GPhoneInd_AtStart(h->ind);
    GPhoneFlags_SetBit(h->flags, 25, 1);
    FUN_081a2c18(h->f600, 0);
    FUN_081a34c0(h->f6b8);
    FUN_081a414c(h->f7e0);
}
