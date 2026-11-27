/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReg {
    int n;
    int stat;
    int pad8;
};

struct Mot {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x65c - 0x8];
    char cops[0x6d4 - 0x65c];
    char pin[0x750 - 0x6d4];
    char reg[4];
};

int FUN_081a35a8(void *r, char **line, int *status, struct GPhoneReg *out) __asm__("FUN_081a35a8");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a3070(void *p) __asm__("FUN_081a3070");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a3568(void *t) __asm__("FUN_081a3568");
int FUN_081a2d0c(void *p) __asm__("FUN_081a2d0c");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");

void Mot_UrcCreg(struct Mot *d, char **p, int *status) __asm__("FUN_08192088");

void Mot_UrcCreg(struct Mot *d, char **p, int *status)
{
    struct GPhoneReg reg;
    int st;

    if (FUN_081a35a8(d->reg, p, status, &reg) == 0) {
        if (reg.n != 0) {
            st = GPhoneSrv_GetRegState(d->srv);
            if (st != reg.stat) {
                FUN_081a2c94(d->cops);
                if (reg.stat == 0)
                    FUN_081a3070(d->pin);
            } else if (st == 0 && GPhoneSrv_GetState(d->srv) != 2) {
                FUN_081a3568(d->reg);
                FUN_081a2d0c(d->cops);
            }
            GPhoneSrv_SetRegState(d->srv, reg.stat);
        }
    } else {
        *status = 2;
    }
}
