/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x74 - 0x1c];
    struct GPhoneReq req;
    char pad80[0x11d0 - 0x80];
    int f11d0;
    char pad11d4[0x129c - 0x11d4];
    unsigned int recMax;
    char pad12a0[0x1670 - 0x12a0];
    signed char recLen;
    char pad1671[0x1674 - 0x1671];
    unsigned int recIdx;
    char pad1678[0x18c0 - 0x1678];
    char job[0x18e0 - 0x18c0];
    char cmd[4];
};

extern char s_083557d4[] __asm__("s_083557d4");
extern char s_083557f4[] __asm__("s_083557f4");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(void *d, unsigned int status), void *d) __asm__("FUN_081672e4");
void AC75_CallReqDone(void *d, unsigned int status) __asm__("FUN_08168cd0");

void AC75_ClearLastDialled(void *arg, unsigned int status) __asm__("FUN_08169128");

void AC75_ClearLastDialled(void *arg, unsigned int status)
{
    struct AC75 *d = arg;
    char buf[484];
    struct GPhoneReq *req = &d->req;
    signed char *len = &d->recLen;
    signed char n = *len;

    if (n <= 13) {
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        d->f11d0 = 0;
    } else if (++d->recIdx <= d->recMax) {
        StarRec_PAL_memset(buf, 'F', n * 2);
        buf[*len * 2] = 0;
        StarRec_PAL_sprintf(d->cmd, s_083557d4, *len, buf);
        GPhoneJob_Start(d->job, d->cmd, 1000, 0, 40000, AC75_ClearLastDialled, d);
    } else {
        StarRec_PAL_sprintf(d->cmd, s_083557f4);
        GPhoneJob_Start(d->job, d->cmd, 1000, 0, 40000, AC75_CallReqDone, d);
    }
}
