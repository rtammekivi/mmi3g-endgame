/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct GsmSia {
    void *phone;
    struct GPhoneSrv *srv;
    int ch;
    int cur;
    char pad10[0x248 - 0x10];
    char job[0x2d8 - 0x248];
    char indJob[4];
};

extern char s_escCr[] __asm__("d_08357433+1");
extern char s_08357438[] __asm__("s_08357438");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(void *j, int result, unsigned int delay) __asm__("FUN_08167340");
int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct GsmSia *, unsigned int), struct GsmSia *d) __asm__("FUN_081672e4");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void GsmSia_AbortReq(struct GsmSia *d, struct GPhoneReq *r) __asm__("FUN_0817df30");

void GsmSia_AbortReq(struct GsmSia *d, struct GPhoneReq *r)
{
    if (r->arg == d->cur) {
        if (GPhoneJob_GetState(d->job) == 3) {
            GPhoneSrv_Write(d->srv, s_escCr, d->ch);
            if (GPhoneJob_GetState(d->indJob) == 0
                && FUN_081672e4(d->indJob, s_08357438, 5000, 0, 2000, 0, 0) != 0)
                GPhoneSrv_Dispatch(d->srv, r, 5, 0);
        } else
            GPhoneJob_Finish(d->job, 1, 0);
        return;
    }
    GPhoneSrv_Dispatch(d->srv, r, 2, 0);
}
