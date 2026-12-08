/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    int ch;
    int callId;
    char pad10[0x94 - 0x10];
    int callId2;
    char pad98[0x2d0 - 0x98];
    char job[0x354 - 0x2d0];
    char job2[0x3e8 - 0x354];
    char ind[4];
};

extern const char d_08358000[] __asm__("d_08358000");
extern const char s_cind[] __asm__("s_08358004");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(void *j, int result, unsigned int delay) __asm__("FUN_08167340");
int GPhoneJob_Start(void *j, const char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout,
                    void (*cb)(struct SieHfp *d, unsigned int status), struct SieHfp *d) __asm__("FUN_081672e4");

void SieHfp_AbortReq(struct SieHfp *d, struct GPhoneReq *r) __asm__("FUN_08188bac");

void SieHfp_AbortReq(struct SieHfp *d, struct GPhoneReq *r)
{
    void *z = 0;
    register int x __asm__("r9");

    __asm__ ("" : "+r" (z) : "r" (x));
    if (r->arg == d->callId) {
        if (GPhoneJob_GetState(d->job) == 3) {
            GPhoneSrv_Write(d->srv, d_08358000, d->ch);
            if (GPhoneJob_GetState(d->ind) == 0
                && GPhoneJob_Start(d->ind, s_cind, 5000, 0, 2000, z, z) != 0)
                GPhoneSrv_Dispatch(d->srv, r, 5, 0);
        } else
            GPhoneJob_Finish(d->job, 1, 0);
        return;
    }
    if (r->arg == d->callId2) {
        if (GPhoneJob_GetState(d->job2) == 3) {
            GPhoneSrv_Write(d->srv, d_08358000, d->ch);
            if (GPhoneJob_GetState(d->ind) == 0
                && GPhoneJob_Start(d->ind, s_cind, 5000, 0, 2000, 0, 0) != 0)
                GPhoneSrv_Dispatch(d->srv, r, 5, 0);
        } else
            GPhoneJob_Finish(d->job2, 1, 0);
        return;
    }
    GPhoneSrv_Dispatch(d->srv, r, 2, 0);
}
