/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    unsigned int arg;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x66c - 0x1c];
    char job[0x40];
    char cmd[4];
};

extern char s_08355b24[] __asm__("s_08355b24");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct AC75 *d, unsigned int status), struct AC75 *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int CSet_UTF8_Encode(int c, char *out) __asm__("CSet_UTF8_Encode");
int FUN_08048444(char *in, char *out, int n) __asm__("FUN_08048444");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");

void AC75_SetRadioBand(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816ab14");

void AC75_SetRadioBand(struct AC75 *d, struct GPhoneReq *req)
{
    char num[4];
    char band[12];
    unsigned int n = req->arg;

    if (GPhoneJob_GetState(d->job) != 0)
        return;
    if (n > 9) {
        CSet_UTF8_Encode(n / 10 + '0', num);
        CSet_UTF8_Encode(n % 10 + '0', num + 1);
    } else {
        CSet_UTF8_Encode(n % 10 + '0', num);
    }
    if (FUN_08048444(num, band, 9) != 0) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    sprintf(d->cmd, s_08355b24, band);
    if (GPhoneJob_Start(d->job, d->cmd, 100, 0, 5000, AC75_ReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
