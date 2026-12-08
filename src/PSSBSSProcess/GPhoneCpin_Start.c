/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    unsigned int code;
    int *arg;
} __attribute__((may_alias));

struct GPhoneCpin {
    unsigned int open : 1;
    unsigned int busy : 1;
    unsigned int pend : 1;
    unsigned int retry : 1;
    unsigned int : 28;
    int (*check)(void *ctx, int res);
    void *ctx;
    char at[0x48 - 0x0c];
    void *feat;
    char *cfg;
    void *job;
    struct GPhoneReq *req;
    char cmd[0x78 - 0x58];
    unsigned int state;
};

extern const char s_cpin2[] __asm__("s_0835a740");
extern const char s_cpin1[] __asm__("s_0835a754");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneCpin *c, unsigned int res), struct GPhoneCpin *c) __asm__("FUN_081672e4");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void GPhoneCpin_Run(struct GPhoneCpin *c, unsigned int res) __asm__("FUN_081a3338");

void GPhoneCpin_Start(struct GPhoneCpin *c, struct GPhoneReq *req, void *job, unsigned int delay, unsigned int timeout) __asm__("FUN_081a30a0");

void GPhoneCpin_Start(struct GPhoneCpin *c, struct GPhoneReq *req, void *job, unsigned int delay, unsigned int timeout)
{
    char pin[21];
    int *a = req->arg;
    register int mode __asm__("r11") = *a++;
    char *p = (char *)a;
    int status = 1;
    register int z __asm__("r10") = 0;
    __asm__ ("" : "+r"(z));
    char *cmd;
    if (GPhoneJob_GetState(job) != 0 || c->busy)
        return;
    cmd = c->cmd;
    cmd[0] = z;
    if (mode != 0) {
        if (mode != 1)
            goto send;
        if (GPhoneParse_String(&p, &status, pin, 21, ',') == 1 && status == 1) {
            sprintf(cmd, s_cpin2, pin, p);
            goto send;
        }
    }
    sprintf(cmd, s_cpin1, p);
send:
    if (c->cmd[0] != 0) {
        if (GPhoneJob_Start(job, c->cmd, delay, 0, timeout, GPhoneCpin_Run, c) != 0)
            GPhoneSrv_Dispatch(c->feat, req, 5, 0);
        else {
            c->busy = 1;
            c->req = req;
            c->job = job;
        }
    } else
        GPhoneSrv_Dispatch(c->feat, req, 4, 0);
}
