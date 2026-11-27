/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Mot {
    void *phone;
    void *srv;
    char pad8[0x94 - 0x8];
    unsigned char flags[0x390 - 0x94];
    char ind[0x4b4 - 0x390];
    char clcc[0x65c - 0x4b4];
    char f65c[0x750 - 0x65c];
    char creg[0x83c - 0x750];
    char f83c[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
void FUN_081a414c(void *p) __asm__("FUN_081a414c");

void Mot_InfoSeqDone(struct Mot *h) __asm__("FUN_081909ac");

void Mot_InfoSeqDone(struct Mot *h)
{
    GPhoneInd_AtStart(h->ind);
    FUN_081a240c(h->clcc);
    GPhoneFlags_SetBit(h->flags, 25, 1);
    FUN_081a2c94(h->f65c);
    FUN_081a34c0(h->creg);
    FUN_081a414c(h->f83c);
}
