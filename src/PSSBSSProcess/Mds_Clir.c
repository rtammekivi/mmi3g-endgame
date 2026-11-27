/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MdsClir {
    unsigned int op;
    unsigned int mode;
};

struct GPhoneReq {
    int id;
    int code;
    struct MdsClir a;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x3d8 - 0x8];
    char job[0x20];
    char cmd[4];
};

extern char s_08356f10[] __asm__("s_08356f10");
extern char s_08356f1c[] __asm__("s_08356f1c");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Mds *d, unsigned int status), struct Mds *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void Mds_ReqDone(struct Mds *d, unsigned int status) __asm__("FUN_08178cf4");

void Mds_Clir(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_0817a254");

void Mds_Clir(struct Mds *d, struct GPhoneReq *req)
{
    struct MdsClir *a = &req->a;

    if (req->a.op - 1 > 1 || (req->a.op == 1 && a->mode > 2)) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    if (a->op == 1)
        sprintf(d->cmd, s_08356f10, a->mode);
    else
        sprintf(d->cmd, s_08356f1c);
    if (GPhoneJob_Start(d->job, d->cmd, 10, 0, 40000, Mds_ReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
