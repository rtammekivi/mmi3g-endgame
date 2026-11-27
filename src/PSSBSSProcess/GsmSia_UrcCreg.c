/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReg {
    int n;
    int stat;
    int pad8;
};

struct GsmSia {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x850 - 0x8];
    char cops[0x8c8 - 0x850];
    char pin[0x944 - 0x8c8];
    char reg[0x97c - 0x944];
    char csq[4];
};

int FUN_081a35a8(void *r, char **line, int *status, struct GPhoneReg *out) __asm__("FUN_081a35a8");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int FUN_081a3070(void *p) __asm__("FUN_081a3070");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int FUN_081a3568(void *t) __asm__("FUN_081a3568");
int FUN_081a2d0c(void *p) __asm__("FUN_081a2d0c");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");

void GsmSia_UrcCreg(struct GsmSia *h, char **line, int *status) __asm__("FUN_0817f3f0");

void GsmSia_UrcCreg(struct GsmSia *h, char **line, int *status)
{
    struct GPhoneReg reg;
    int st;

    if (FUN_081a35a8(h->reg, line, status, &reg) == 0) {
        if (reg.n != 0) {
            st = GPhoneSrv_GetRegState(h->srv);
            if (st != reg.stat) {
                FUN_081a2c94(h->cops);
                FUN_081a3788(h->csq);
                if (reg.stat == 0)
                    FUN_081a3070(h->pin);
            } else if (st == 0 && GPhoneSrv_GetState(h->srv) != 2) {
                FUN_081a3568(h->reg);
                FUN_081a2d0c(h->cops);
            }
            GPhoneSrv_SetRegState(h->srv, reg.stat);
        }
    } else {
        *status = 2;
    }
}
