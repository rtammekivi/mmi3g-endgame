/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MdsCcwa {
    unsigned int mode;
    unsigned int cls;
};

struct GPhoneReq {
    int id;
    int code;
    struct MdsCcwa a;
};

struct MdsCw {
    int status;
    unsigned int active;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1c8 - 0x8];
    struct MdsCw cw[8];
    char pad208[0x3d8 - 0x208];
    char job[0x20];
    char cmd[4];
};

extern char s_08356f00[] __asm__("s_08356f00");
extern char s_08356ed0[] __asm__("d_08356eca+6");
extern char s_08356ee4[] __asm__("d_08356ee2+2");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Mds *d, unsigned int status), struct Mds *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void Mds_CallWaitingDone(struct Mds *d, unsigned int status) __asm__("FUN_08178e20");

void Mds_CallWaiting(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_0817a11c");

void Mds_CallWaiting(struct Mds *d, struct GPhoneReq *req)
{
    struct MdsCcwa *a = &req->a;
    unsigned int cls;
    char buf[12];

    if (req->a.mode > 2 || a->cls > 255) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    sprintf(d->cmd, s_08356f00, req->a.mode);
    if (a->cls != 0) {
        sprintf(buf, s_08356ed0, a->cls);
        StarRec_PAL_strcat(d->cmd, buf);
        cls = a->cls;
    } else
        cls = 7;
    StarRec_PAL_strcat(d->cmd, s_08356ee4);
    StarRec_PAL_memset(d->cw, 0, sizeof d->cw);
    d->cw[0].active = cls & 1;
    d->cw[1].active = cls & 2;
    d->cw[2].active = cls & 4;
    d->cw[3].active = cls & 8;
    d->cw[4].active = cls & 16;
    d->cw[5].active = cls & 32;
    d->cw[6].active = cls & 64;
    d->cw[7].active = cls & 128;
    if (GPhoneJob_Start(d->job, d->cmd, 10, 0, 40000, Mds_CallWaitingDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
