/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReg {
    int n;
    int stat;
    int pad8;
};

struct Hfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x6fc - 0x8];
    char cops[0x774 - 0x6fc];
    char reg[0x7ac - 0x774];
    char csq[4];
};

int FUN_081a35a8(void *r, char **line, int *status, struct GPhoneReg *out) __asm__("FUN_081a35a8");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");

void Hfp15_UrcCreg(struct Hfp15 *d, char **p, int *status) __asm__("FUN_0818ceb0");

void Hfp15_UrcCreg(struct Hfp15 *d, char **p, int *status)
{
    struct GPhoneReg reg;

    if (FUN_081a35a8(d->reg, p, status, &reg) == 0) {
        if (reg.n != 0) {
            if (GPhoneSrv_GetRegState(d->srv) != reg.stat) {
                FUN_081a2c94(d->cops);
                FUN_081a3788(d->csq);
            }
            GPhoneSrv_SetRegState(d->srv, reg.stat);
        }
    } else {
        *status = 2;
    }
}
