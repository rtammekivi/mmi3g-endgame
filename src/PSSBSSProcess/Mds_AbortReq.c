/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct MdsFlags {
    unsigned int f0 : 3;
    unsigned int ussdAbort : 1;
    unsigned int : 28;
};

struct Mds {
    struct MdsFlags fl;
    struct GPhoneSrv *srv;
    int ch;
    int padc;
    int cur;
    int mode;
    void *ussd;
    char pad1c[0x3b4 - 0x1c];
    char indJob[0x3d8 - 0x3b4];
    char job[4];
};

extern char s_escCr[] __asm__("d_08356e8b+1");
extern char s_08356e80[] __asm__("s_08356e80");
extern char s_08356e28[] __asm__("s_08356e28");

int FUN_081a511c(void *u) __asm__("FUN_081a511c");
int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Finish(void *j, int result, unsigned int delay) __asm__("FUN_08167340");
int GPhoneSrv_Write(struct GPhoneSrv *d, const char *buf, int ch) __asm__("FUN_0815c9bc");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct Mds *, unsigned int), struct Mds *d) __asm__("FUN_081672e4");
void Mds_UssdAbortDone(struct Mds *d, unsigned int status) __asm__("FUN_08179498");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Mds_AbortReq(struct Mds *d, struct GPhoneReq *r) __asm__("FUN_081797d0");

void Mds_AbortReq(struct Mds *d, struct GPhoneReq *r)
{
    if (r->arg == d->cur) {
        if (d->mode == 10) {
            struct MdsFlags *fl = &d->fl;

            if (fl->ussdAbort)
                return;
            if (FUN_081a511c(d->ussd) != 0) {
                if (GPhoneJob_GetId(d->job) == 0) {
                    GPhoneJob_Finish(d->job, 1, 0);
                    if (FUN_081672e4(d->job, s_08356e80, 500, 0, 30000, Mds_UssdAbortDone, d) != 0)
                        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
                } else
                    GPhoneSrv_Write(d->srv, s_escCr, d->ch);
                fl->ussdAbort = 1;
                return;
            }
        } else {
            if (GPhoneJob_GetState(d->job) == 3) {
                GPhoneSrv_Write(d->srv, s_escCr, d->ch);
                if (GPhoneJob_GetState(d->indJob) == 0
                    && FUN_081672e4(d->indJob, s_08356e28, 5000, 0, 2000, 0, 0) != 0)
                    GPhoneSrv_Dispatch(d->srv, r, 5, 0);
            } else
                GPhoneJob_Finish(d->job, 1, 0);
            return;
        }
    }
    GPhoneSrv_Dispatch(d->srv, r, 2, 0);
}
