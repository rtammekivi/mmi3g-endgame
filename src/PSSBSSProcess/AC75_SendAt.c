/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    char *arg;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x66c - 0x1c];
    char job[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *, unsigned int), struct AC75 *d) __asm__("FUN_081672e4");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void AC75_SendAt(struct AC75 *d, struct GPhoneReq *r) __asm__("FUN_081697d8");

void AC75_SendAt(struct AC75 *d, struct GPhoneReq *r)
{
    char *cmd = r->arg;

    if (cmd == 0)
        GPhoneSrv_Dispatch(d->srv, r, 4, 0);
    else if (GPhoneJob_GetState(d->job) == 0
             && FUN_081672e4(d->job, cmd, 1000, 0, 90000, AC75_ReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
}
