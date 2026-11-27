/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct N3230 {
    char pad0[0x94];
    unsigned char flags[0x390 - 0x94];
    char ind[0x4b4 - 0x390];
    char clcc[0x7b8 - 0x4b4];
    char f7b8[0x830 - 0x7b8];
    char creg[0x868 - 0x830];
    char f868[0x954 - 0x868];
    char f954[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
void FUN_081a414c(void *p) __asm__("FUN_081a414c");

void N3230_InfoSeqDone(struct N3230 *h) __asm__("FUN_08174110");

void N3230_InfoSeqDone(struct N3230 *h)
{
    GPhoneInd_AtStart(h->ind);
    FUN_081a240c(h->clcc);
    GPhoneFlags_SetBit(h->flags, 25, 1);
    FUN_081a2c94(h->f7b8);
    FUN_081a34c0(h->creg);
    FUN_081a3788(h->f868);
    FUN_081a414c(h->f954);
}
