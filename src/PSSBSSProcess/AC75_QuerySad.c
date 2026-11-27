/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0xc0 - 0x1c];
    struct GPhoneParam param;
    char padfc[0x66c - 0xfc];
    char job[4];
};

extern char s_08355814[] __asm__("s_08355814");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int FUN_081672e4(void *t, char *cmd, int a, int b, int c, void (*cb)(struct AC75 *, unsigned int), struct AC75 *d) __asm__("FUN_081672e4");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void AC75_QuerySad(struct AC75 *d, struct GPhoneReq *r) __asm__("FUN_081698e0");

void AC75_QuerySad(struct AC75 *d, struct GPhoneReq *r)
{
    struct GPhoneParam *p = &d->param;

    if (GPhoneJob_GetState(d->job) == 0) {
        p->type = 4;
        if (FUN_081672e4(d->job, s_08355814, 501, 0, 6000, AC75_ReqDone, d) != 0)
            GPhoneSrv_Dispatch(d->srv, r, 5, 0);
    }
}
