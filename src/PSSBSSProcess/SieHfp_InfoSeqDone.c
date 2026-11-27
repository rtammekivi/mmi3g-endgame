/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x11c - 0x8];
    unsigned char flags[0x4a0 - 0x11c];
    char ind[0x5c4 - 0x4a0];
    char clcc[0x610 - 0x5c4];
    char f610[0x704 - 0x610];
    char creg[0x73c - 0x704];
    char csq[0x828 - 0x73c];
    char f828[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a2c18(void *p, int v) __asm__("FUN_081a2c18");
int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
void FUN_081a414c(void *p) __asm__("FUN_081a414c");

void SieHfp_InfoSeqDone(struct SieHfp *h) __asm__("FUN_08188340");

void SieHfp_InfoSeqDone(struct SieHfp *h)
{
    GPhoneInd_AtStart(h->ind);
    FUN_081a240c(h->clcc);
    GPhoneFlags_SetBit(h->flags, 25, 1);
    FUN_081a2c18(h->f610, 0);
    FUN_081a34c0(h->creg);
    FUN_081a3788(h->csq);
    FUN_081a414c(h->f828);
}
