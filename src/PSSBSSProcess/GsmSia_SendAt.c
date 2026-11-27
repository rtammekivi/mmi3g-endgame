/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    char *arg;
};

struct GsmSia {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x248 - 0x8];
    char job[4];
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct GsmSia *, unsigned int), struct GsmSia *d) __asm__("FUN_081672e4");
void GsmSia_AtReqDone(struct GsmSia *d, unsigned int status) __asm__("FUN_0817d998");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void GsmSia_SendAt(struct GsmSia *d, struct GPhoneReq *r) __asm__("FUN_0817e060");

void GsmSia_SendAt(struct GsmSia *d, struct GPhoneReq *r)
{
    char *cmd = r->arg;

    if (cmd == 0)
        GPhoneSrv_Dispatch(d->srv, r, 4, 0);
    else if (GPhoneJob_GetState(d->job) == 0
        && FUN_081672e4(d->job, cmd, 1000, 0, 90000, GsmSia_AtReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, r, 5, 0);
}
