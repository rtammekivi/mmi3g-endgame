/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mds {
    char pad0[0x658];
    char ind[0x77c - 0x658];
    char clcc[0xa80 - 0x77c];
    char cops[0xaf8 - 0xa80];
    char creg[0xb30 - 0xaf8];
    char fb30[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
void FUN_081a3788(void *r) __asm__("FUN_081a3788");

void Mds_InfoSeqDone(struct Mds *h) __asm__("FUN_08178a50");

void Mds_InfoSeqDone(struct Mds *h)
{
    GPhoneInd_AtStart(h->ind);
    FUN_081a240c(h->clcc);
    FUN_081a2c94(h->cops);
    FUN_081a34c0(h->creg);
    FUN_081a3788(h->fb30);
}
