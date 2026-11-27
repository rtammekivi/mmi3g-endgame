/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSia {
    char pad0[0x408];
    char ind[0x52c - 0x408];
    char clcc[0x850 - 0x52c];
    char cops[0x944 - 0x850];
    char creg[0x97c - 0x944];
    char csq[0xa68 - 0x97c];
    char fa68[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int FUN_081a414c(void *p) __asm__("FUN_081a414c");

void GsmSia_InfoSeqDone(struct GsmSia *h) __asm__("FUN_0817d6a0");

void GsmSia_InfoSeqDone(struct GsmSia *h)
{
    GPhoneInd_AtStart(h->ind);
    FUN_081a240c(h->clcc);
    FUN_081a2c18(h->cops, 0);
    FUN_081a34c0(h->creg);
    FUN_081a3788(h->csq);
    FUN_081a414c(h->fa68);
}
