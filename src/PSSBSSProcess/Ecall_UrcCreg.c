/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReg {
    int n;
    int stat;
    int pad8;
};

struct Ecall {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x8b0 - 0x8];
    char reg[0x8e8 - 0x8b0];
    char f8e8[0x920 - 0x8e8];
    char cops[4];
};

int FUN_081a35a8(void *r, char **line, int *status, struct GPhoneReg *out) __asm__("FUN_081a35a8");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int FUN_081a2c94(void *p) __asm__("FUN_081a2c94");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");

void Ecall_UrcCreg(struct Ecall *h, char **line, int *status) __asm__("FUN_081a0888");

void Ecall_UrcCreg(struct Ecall *h, char **line, int *status)
{
    struct GPhoneReg reg;

    if (FUN_081a35a8(h->reg, line, status, &reg) == 0) {
        if (reg.n != 0) {
            if (GPhoneSrv_GetRegState(h->srv) != reg.stat) {
                FUN_081a2c94(h->cops);
                FUN_081a3788(h->f8e8);
            }
            GPhoneSrv_SetRegState(h->srv, reg.stat);
        }
    } else {
        *status = 2;
    }
}
