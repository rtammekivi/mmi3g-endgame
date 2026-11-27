/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    unsigned int mute;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x3d8 - 0x8];
    char job[0x20];
    char cmd[4];
};

extern char s_08356f34[] __asm__("s_08356f34");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Mds *d, unsigned int status), struct Mds *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void Mds_ReqDone(struct Mds *d, unsigned int status) __asm__("FUN_08178cf4");

void Mds_SetMute(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_0817a3c0");

void Mds_SetMute(struct Mds *d, struct GPhoneReq *req)
{
    if (req->mute > 1) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    sprintf(d->cmd, s_08356f34, req->mute);
    if (GPhoneJob_Start(d->job, d->cmd, 100, 0, 5000, Mds_ReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
