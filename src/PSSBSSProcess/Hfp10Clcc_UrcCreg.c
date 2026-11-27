/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReg {
    int n;
    int stat;
    int pad8;
};

struct Hfp10Clcc {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x88c - 0x8];
    char cops[0x904 - 0x88c];
    char reg[0x93c - 0x904];
    char f70c[4];
};

int FUN_081a35a8(void *r, char **line, int *status, struct GPhoneReg *out) __asm__("FUN_081a35a8");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");

void Hfp10Clcc_UrcCreg(struct Hfp10Clcc *h, char **line, int *status) __asm__("FUN_081984e8");

void Hfp10Clcc_UrcCreg(struct Hfp10Clcc *h, char **line, int *status)
{
    struct GPhoneReg reg;

    if (FUN_081a35a8(h->reg, line, status, &reg) == 0) {
        if (reg.n != 0) {
            if (GPhoneSrv_GetRegState(h->srv) != reg.stat) {
                FUN_081a2c94(h->cops);
                FUN_081a3788(h->f70c);
            }
            GPhoneSrv_SetRegState(h->srv, reg.stat);
        }
    } else {
        *status = 2;
    }
}
