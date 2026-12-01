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

extern char s_fac_none[] __asm__("d_0835ab09+3");
extern char s_fac_ao[] __asm__("d_0835ab09+7");
extern char s_fac_oi[] __asm__("d_0835ab09+11");
extern char s_fac_ox[] __asm__("d_0835ab09+15");
extern char s_fac_ai[] __asm__("d_0835ab09+19");
extern char s_fac_ir[] __asm__("d_0835ab09+23");
extern char s_fac_ab[] __asm__("d_0835ab09+27");
extern char s_fac_ag[] __asm__("d_0835ab09+31");
extern char s_fac_ac[] __asm__("d_0835ab09+35");
extern char s_fac_sc[] __asm__("d_0835ab09+39");

extern char s_ATCLCK[] __asm__("s_0835ab34");
extern char s_clsq[] __asm__("s_0835ab44");
extern char s_pwd[] __asm__("s_0835ab4c");
extern char s_cls[] __asm__("d_0835ab52+2");
extern char s_ATD330[] __asm__("s_0835ab58");
extern char s_ATD333[] __asm__("s_0835ab64");
extern char s_ATD353[] __asm__("s_0835ab70");
extern char s_cr[] __asm__("d_0835ab7b+1");

int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strcat(char *d, const char *s) __asm__("FUN_080468b4");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void GPhoneLock_Done(struct GPhoneLock *l, unsigned int res) __asm__("FUN_081a6540");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct GPhoneLock *l, unsigned int res), struct GPhoneLock *l) __asm__("FUN_081672e4");

int GPhoneLock_Set(struct GPhoneLock *l, struct GPhoneReq *req0, void *job, unsigned int delay, unsigned int timeout) __asm__("FUN_081a62c4");

int GPhoneLock_Set(struct GPhoneLock *l, struct GPhoneReq *req0, void *job, unsigned int delay, unsigned int timeout)
{
    char tmp[52];
    int ret = 1;
    struct GPhoneLockArg *a = &req0->a;
    register struct GPhoneReq *req __asm__("r12") = req0;
    char *fac;
    if (a->mode > 2 || a->fac > 8 || (a->mode != 2 && a->pwd == 0)) {
        GPhoneSrv_Dispatch(l->srv, req, 4, 0);
    } else if (GPhoneJob_GetState(job) == 0) {
    l->req = req;
    fac = s_fac_none;
    switch (a->fac) {
    case 0:
        fac = s_fac_ao;
        break;
    case 1:
        fac = s_fac_oi;
        break;
    case 2:
        fac = s_fac_ox;
        break;
    case 3:
        fac = s_fac_ai;
        break;
    case 4:
        fac = s_fac_ir;
        break;
    case 5:
        fac = s_fac_ab;
        break;
    case 6:
        fac = s_fac_ag;
        break;
    case 7:
        fac = s_fac_ac;
        break;
    case 8:
        fac = s_fac_sc;
        break;
    }
    sprintf(l->cmd, s_ATCLCK, fac, a->mode);
    if (a->mode == 2) {
        if (a->cls != 0) {
            sprintf(tmp, s_clsq, a->cls);
            StarRec_PAL_strcat(l->cmd, tmp);
        }
    } else {
        sprintf(tmp, s_pwd, a->pwd);
        StarRec_PAL_strcat(l->cmd, tmp);
        if (a->cls != 0) {
            sprintf(tmp, s_cls, a->cls);
            StarRec_PAL_strcat(l->cmd, tmp);
        }
    }
    if (a->mode == 2 && a->cls == 0) {
        if (a->fac == 5)
            StarRec_PAL_strcpy(l->cmd, s_ATD330);
        else if (a->fac == 6)
            StarRec_PAL_strcpy(l->cmd, s_ATD333);
        else if (a->fac == 7)
            StarRec_PAL_strcpy(l->cmd, s_ATD353);
    }
    StarRec_PAL_strcat(l->cmd, s_cr);
    ret = GPhoneJob_Start(job, l->cmd, delay, 0, timeout, GPhoneLock_Done, l);
    if (ret != 0)
        GPhoneSrv_Dispatch(l->srv, req, 5, 0);
    }
    return ret;
}
