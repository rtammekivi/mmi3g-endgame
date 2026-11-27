/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    char *arg;
};

struct N6310 {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x248 - 0x8];
    char job[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct N6310 *, unsigned int), struct N6310 *d) __asm__("FUN_081672e4");
void N6310_AtReqDone(struct N6310 *d, unsigned int status) __asm__("FUN_08176950");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void N6310_SendAt(struct N6310 *d, struct GPhoneReq *r) __asm__("FUN_08176dcc");

void N6310_SendAt(struct N6310 *d, struct GPhoneReq *r)
{
    char *cmd = r->arg;

    if (cmd == 0)
        GPhoneSrv_Dispatch(d->srv, r, 4, 0);
    else if (GPhoneJob_GetState(d->job) == 0
        && FUN_081672e4(d->job, cmd, 1000, 0, 90000, N6310_AtReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
}
