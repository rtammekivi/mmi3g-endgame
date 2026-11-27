/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct Hfp10 {
    void *phone;
    struct GPhoneSrv *srv;
    int ch;
    int cur;
    char pad10[0x250 - 0x10];
    char job[0x328 - 0x250];
    char indJob[4];
};

extern char s_escCr[] __asm__("d_083561e3+9");
extern char s_083561f0[] __asm__("s_083561f0");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(void *j, int result, unsigned int delay) __asm__("FUN_08167340");
int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct Hfp10 *, unsigned int), struct Hfp10 *d) __asm__("FUN_081672e4");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Hfp10_AbortReq(struct Hfp10 *d, struct GPhoneReq *r) __asm__("FUN_081720cc");

void Hfp10_AbortReq(struct Hfp10 *d, struct GPhoneReq *r)
{
    if (r->arg == d->cur) {
        if (GPhoneJob_GetState(d->job) == 3) {
            GPhoneSrv_Write(d->srv, s_escCr, d->ch);
            if (GPhoneJob_GetState(d->indJob) == 0
                && FUN_081672e4(d->indJob, s_083561f0, 5000, 0, 2000, 0, 0) != 0)
                GPhoneSrv_Dispatch(d->srv, r, 5, 0);
        } else
            GPhoneJob_Finish(d->job, 1, 0);
    } else
        GPhoneSrv_Dispatch(d->srv, r, 2, 0);
}
