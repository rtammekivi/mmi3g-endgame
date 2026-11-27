/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReg {
    int n;
    int stat;
    int pad8;
};

struct AC75 {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int pending : 1;
    unsigned int : 28;
    char pad4[0x18 - 4];
    struct GPhoneSrv *srv;
    char pad1c[0xc6c - 0x1c];
    char copsJob[0x10a0 - 0xc6c];
    char pin[0x111c - 0x10a0];
    char r111c[0x1154 - 0x111c];
    char r1154[0x1b44 - 0x1154];
    char atReq[4];
};

int FUN_081a35a8(void *r, char **line, int *status, struct GPhoneReg *out) __asm__("FUN_081a35a8");
int GPhoneSrv_GetRegState(struct GPhoneSrv *d) __asm__("FUN_0815b3c4");
int GPhoneJob_Trigger(void *j) __asm__("FUN_08167388");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int GPhoneAtReq_Start(void *r) __asm__("FUN_08167c2c");
int FUN_081a3070(void *r) __asm__("FUN_081a3070");
int GPhoneSrv_SetRegState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c600");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");

void AC75_UrcCREG(struct AC75 *d, char **line, int *status) __asm__("FUN_0816c88c");

void AC75_UrcCREG(struct AC75 *d, char **line, int *status)
{
    int searching = 0;
    struct GPhoneReg reg;

    if (FUN_081a35a8(d->r111c, line, status, &reg) == 0 && reg.n != 0) {
        if (GPhoneSrv_GetRegState(d->srv) != reg.stat
            && (reg.stat != 0 || GPhoneSrv_GetRegState(d->srv) != 6)) {
            GPhoneJob_Trigger(d->copsJob);
            FUN_081a3788(d->r1154);
            if (reg.stat == 0) {
                searching = 1;
                GPhoneAtReq_Start(d->atReq);
                FUN_081a3070(d->pin);
            } else
                GPhoneSrv_SetRegState(d->srv, reg.stat);
        } else if (reg.stat == 0 && GPhoneSrv_GetRegState(d->srv) == 0) {
            GPhoneAtReq_Start(d->atReq);
            searching = 1;
        }
    }
    if (!searching && d->pending) {
        AC75_ReqDone(d, 0);
        d->pending = 0;
    } else
        *status = 2;
}
