/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneReq;

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x66c - 0x1c];
    char job[4];
};

extern char s_08355898[] __asm__("s_08355898");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct AC75 *d, unsigned int status), struct AC75 *d) __asm__("FUN_081672e4");
void FUN_081693c8(struct AC75 *d, unsigned int status) __asm__("FUN_081693c8");

void AC75_PowerOff(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_08169ee8");

void AC75_PowerOff(struct AC75 *d, struct GPhoneReq *req)
{
    if (GPhoneJob_GetState(d->job) == 0) {
        if (GPhoneJob_Start(d->job, s_08355898, 1000, 0, 10000, FUN_081693c8, d) != 0)
            GPhoneSrv_Dispatch(d->srv, req, 5, 0);
    }
}
