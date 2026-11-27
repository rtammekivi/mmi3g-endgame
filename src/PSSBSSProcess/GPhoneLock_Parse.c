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
};

struct GPhoneLockInfo {
    unsigned int status;
    unsigned int fac;
    unsigned int cls;
};

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_UInt(char **p, int *status, unsigned int *out, char c) __asm__("FUN_08163a84");
int GPhoneSrv_SendBlob(void *s, int ev, void *data, unsigned int len) __asm__("FUN_0815b2d0");

int GPhoneLock_Parse(struct GPhoneLock *l, char **line, struct GPhoneReq *req, void *job, int *status) __asm__("FUN_081a64a8");

int GPhoneLock_Parse(struct GPhoneLock *l, char **line, struct GPhoneReq *req, void *job, int *status)
{
    struct GPhoneLockInfo info;
    unsigned int st = 0;
    unsigned int cls = 0;
    struct GPhoneLockInfo *p;
    if (GPhoneJob_GetState(job) != 3 || req->code != 66)
        *status = 2;
    else {
        if (GPhoneParse_UInt(line, status, &st, ',') != 0)
            GPhoneParse_UInt(line, status, &cls, 0);
        if (*status == 1) {
            info.fac = req->a.fac;
            info.status = st;
            info.cls = cls;
            p = &info;
            GPhoneSrv_SendBlob(l->srv, 1, &p, sizeof info);
        }
    }
    return 0;
}
