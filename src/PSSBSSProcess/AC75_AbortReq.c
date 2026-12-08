/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct AC75Flags {
    unsigned int f0 : 4;
    unsigned int ussdAbort : 1;
    unsigned int : 27;
};

struct AC75 {
    struct AC75Flags fl;
    char pad4[0x18 - 0x4];
    struct GPhoneSrv *srv;
    int ch;
    int ch2;
    char pad24[0x28 - 0x24];
    int cur;
    int mode;
    void *ussd;
    char pad34[0x74 - 0x34];
    int cur2;
    char pad78[0x66c - 0x78];
    char job[0x68c - 0x66c];
    char job2[0xb9c - 0x68c];
    char chJob[2][0x20];
    char padbdc[0xbe4 - 0xbdc];
    int cur3;
    char padbe8[0xc30 - 0xbe8];
    char job3[4];
};

extern char s_escCr[] __asm__("d_0835580f+1");
extern char s_cusd2[] __asm__("s_08355804");
extern char s_at[] __asm__("d_08355518");

int FUN_081a511c(void *u) __asm__("FUN_081a511c");
int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(void *j, int result, unsigned int delay) __asm__("FUN_08167340");
int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");
int GPhoneJob_Start(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *, unsigned int), struct AC75 *d) __asm__("FUN_081672e4");
void AC75_ReqCancel(struct AC75 *d, unsigned int status) __asm__("FUN_0816957c");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void AC75_AbortReq(struct AC75 *d, struct GPhoneReq *r) __asm__("FUN_081695ac");

void AC75_AbortReq(struct AC75 *d, struct GPhoneReq *r)
{
    struct AC75Flags *fl = 0;

    __asm__ ("" : "+r" (fl) : "r" (r));
    if (r->arg == d->cur) {
        if (d->mode == 10) {
            fl = &d->fl;
            if (fl->ussdAbort)
                return;
            if (FUN_081a511c(d->ussd) != 0) {
                if (GPhoneJob_GetId(d->job) == 0) {
                    GPhoneJob_Finish(d->job, 1, 0);
                    if (GPhoneJob_Start(d->job, s_cusd2, 500, 0, 30000, AC75_ReqCancel, d) != 0) {
                        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
                        __asm__ volatile ("" : : "r" (fl));
                    }
                } else
                    GPhoneSrv_Write(d->srv, s_escCr, d->ch);
                fl->ussdAbort = 1;
                return;
            }
        } else {
            if (GPhoneJob_GetState(d->job) == 3) {
                GPhoneSrv_Write(d->srv, s_escCr, d->ch);
                if (GPhoneJob_GetState(d->chJob[d->ch]) == 0
                    && GPhoneJob_Start(d->chJob[d->ch], s_at, 5000, 0, 2000, (void *)fl, (void *)fl) != 0)
                    GPhoneSrv_Dispatch(d->srv, r, 5, 0);
            } else
                GPhoneJob_Finish(d->job, 1, 0);
            return;
        }
    } else if (r->arg == d->cur2) {
        if (GPhoneJob_GetState(d->job2) == 3) {
            GPhoneSrv_Write(d->srv, s_escCr, d->ch2);
            if (GPhoneJob_GetState(d->chJob[d->ch2]) == 0
                && GPhoneJob_Start(d->chJob[d->ch2], s_at, 5000, 0, 2000, (void *)fl, (void *)fl) != 0)
                GPhoneSrv_Dispatch(d->srv, r, 5, 0);
        } else
            GPhoneJob_Finish(d->job2, 1, 0);
        return;
    } else if (r->arg == d->cur3) {
        if (GPhoneJob_GetState(d->job3) == 3) {
            GPhoneSrv_Write(d->srv, s_escCr, d->ch2);
            if (GPhoneJob_GetState(d->chJob[d->ch2]) == 0
                && GPhoneJob_Start(d->chJob[d->ch2], s_at, 5000, 0, 2000, 0, 0) != 0)
                GPhoneSrv_Dispatch(d->srv, r, 5, 0);
        } else
            GPhoneJob_Finish(d->job3, 1, 0);
        return;
    }
    GPhoneSrv_Dispatch(d->srv, r, 2, 0);
}
