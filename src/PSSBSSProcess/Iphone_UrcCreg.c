/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReg {
    int n;
    int stat;
    int pad8;
};

struct Iphone {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x68c - 0x8];
    char cops[0x6c8 - 0x68c];
    char reg[0x700 - 0x6c8];
    char f70c[4];
};

int FUN_081a35a8(void *r, char **line, int *status, struct GPhoneReg *out) __asm__("FUN_081a35a8");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");

void Iphone_UrcCreg(struct Iphone *h, char **line, int *status) __asm__("FUN_0819b188");

void Iphone_UrcCreg(struct Iphone *h, char **line, int *status)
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
