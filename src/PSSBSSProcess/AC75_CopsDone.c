/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneSrvOperIn {
    int mode;
    int code;
    char mccMnc[8];
    char longName[27];
    char shortName[9];
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0xc6c - 0x1c];
    char copsJob[0xc8c - 0xc6c];
    struct GPhoneSrvOperIn oper;
};

int GPhoneSrv_SetOperator(struct GPhoneSrv *s, struct GPhoneSrvOperIn *in) __asm__("FUN_0815c4b4");
int GPhoneSrv_GetState(struct GPhoneSrv *d) __asm__("FUN_0815b32c");
int GPhoneJob_Resend(void *j, unsigned int delay) __asm__("FUN_08167318");

int AC75_CopsDone(struct AC75 *d, unsigned int status) __asm__("FUN_08169214");

int AC75_CopsDone(struct AC75 *d, unsigned int status)
{
    unsigned int delay = 1000;

    if (status == 0) {
        GPhoneSrv_SetOperator(d->srv, &d->oper);
        delay = 30000;
    }
    if (GPhoneSrv_GetState(d->srv) == 2)
        GPhoneJob_Resend(d->copsJob, delay);
}
