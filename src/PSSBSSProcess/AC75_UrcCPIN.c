/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x250 - 0x1c];
    unsigned char flags[0x624 - 0x250];
    char setupAt[0x644 - 0x624];
    char **setupCmd;
    char pad648[0xc6c - 0x648];
    char copsJob[0xd98 - 0xc6c];
    char ind[0xebc - 0xd98];
    char colp[0x10a0 - 0xebc];
    char pin[0x111c - 0x10a0];
    char r111c[0x1154 - 0x111c];
    char r1154[4];
};

extern char *ac75_setup_cmds[] __asm__("d_083a0907+74281");
extern char s_08355cec[] __asm__("s_08355cec");

int FUN_081a31b0(void *pin, char **line, int *status, int *out) __asm__("FUN_081a31b0");
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");
int FUN_081a240c(void *t) __asm__("FUN_081a240c");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void *cb, struct AC75 *d) __asm__("FUN_081672e4");
void AC75_SetupStep(struct AC75 *d) __asm__("FUN_0816875c");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
int FUN_081a3788(void *r) __asm__("FUN_081a3788");
int AC75_CopsDone(struct AC75 *d, unsigned int status) __asm__("FUN_08169214");
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");
int GPhoneSrv_SetParam7(struct GPhoneSrv *s, unsigned int v) __asm__("FUN_0815ae9c");
int GPhoneSrv_SetParam27(struct GPhoneSrv *s, int v) __asm__("FUN_0815b0d0");

void AC75_UrcCPIN(struct AC75 *d, char **line, int *status) __asm__("FUN_0816c71c");

void AC75_UrcCPIN(struct AC75 *d, char **line, int *status)
{
    int pin;

    if (FUN_081a31b0(d->pin, line, status, &pin) == 0) {
        if (pin == 2) {
            if (GPhoneFlags_TestBit(d->flags, 19) == 0)
                FUN_081a240c(d->colp);
            if (pin != GPhoneSrv_GetState(d->srv)) {
                d->setupCmd = ac75_setup_cmds;
                if (GPhoneJob_Start(d->setupAt, *ac75_setup_cmds, 1000, 0, 3000, AC75_SetupStep, d) == 0)
                    d->setupCmd++;
                GPhoneInd_AtStart(d->ind);
                FUN_081a34c0(d->r111c);
                FUN_081a3788(d->r1154);
                GPhoneJob_Start(d->copsJob, s_08355cec, 101, 0, 10000, AC75_CopsDone, d);
            }
        } else if (GPhoneFlags_TestBit(d->flags, 19) != 0)
            GPhoneFlags_SetBit(d->flags, 19, 0);
        GPhoneSrv_SetParam7(d->srv, pin);
        GPhoneSrv_SetParam27(d->srv, 1);
    } else {
        GPhoneSrv_SetParam7(d->srv, 0);
        *status = 2;
    }
}
