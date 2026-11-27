/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReg {
    int n;
    int stat;
    int pad8;
};

struct MotHfp15 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x898 - 0x8];
    char cops[0x910 - 0x898];
    char reg[0x948 - 0x910];
    char csq[4];
};

int FUN_081a35a8(void *r, char **line, int *status, struct GPhoneReg *out) __asm__("FUN_081a35a8");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");

void MotHfp15_UrcCreg(struct MotHfp15 *d, char **p, int *status) __asm__("FUN_0819518c");

void MotHfp15_UrcCreg(struct MotHfp15 *d, char **p, int *status)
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
