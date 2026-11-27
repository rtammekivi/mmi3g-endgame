/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneLockArg {
    unsigned int mode;
    unsigned int fac;
    int cls;
    char *pwd;
};

struct GPhoneReq {
    int id;
    unsigned int code;
    struct GPhoneLockArg a;
};

struct GPhoneLock {
    unsigned int open : 1;
    unsigned int : 31;
    void *srv;
    char cmd[0x48 - 0x08];
    struct GPhoneReq *req;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneSrv_Complete(void *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void GPhoneLock_Done(struct GPhoneLock *l, unsigned int res) __asm__("FUN_081a6540");

void GPhoneLock_Done(struct GPhoneLock *l, unsigned int res)
{
    char resp[60];
    StarRec_PAL_memset(resp, 0, sizeof resp);
    if (l->req == 0)
        return;
    switch (res) {
    case 0:
        GPhoneSrv_Complete(l->srv, l->req, resp);
        break;
    case 1:
        GPhoneSrv_Dispatch(l->srv, l->req, 3, 0);
        break;
    case 2:
        GPhoneSrv_Dispatch(l->srv, l->req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(l->srv, l->req, 5, 0);
        break;
    }
    StarRec_PAL_memset(l->cmd, 0, sizeof l->cmd);
    l->req = 0;
}
