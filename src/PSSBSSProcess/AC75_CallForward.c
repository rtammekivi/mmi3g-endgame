/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct AC75Ccfc {
    unsigned int reason;
    unsigned int mode;
    int type;
    char *number;
    int pad10;
    int time;
};

struct GPhoneReq {
    int id;
    int code;
    struct AC75Ccfc a;
};

struct AC75 {
    char pad0[0x18];
    struct GPhoneSrv *srv;
    char pad1c[0x66c - 0x1c];
    char job[0x40];
    char cmd[4];
};

extern const char s_ccfc[] __asm__("s_08355b6c");
extern const char s_number[] __asm__("d_08355b7a+2");
extern const char s_type[] __asm__("s_08355b80");
extern const char s_typeTime[] __asm__("d_08355b85+3");
extern const char s_time[] __asm__("s_08355b8c");
extern const char s_end[] __asm__("d_08355b92+2");
extern const char s_atd2[] __asm__("s_08355b98");
extern const char s_atd4[] __asm__("s_08355ba4");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout,
                    void (*cb)(struct AC75 *d, unsigned int status), struct AC75 *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void AC75_ReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_08168b74");

void AC75_CallForward(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_0816af44");

void AC75_CallForward(struct AC75 *d, struct GPhoneReq *req)
{
    struct AC75Ccfc *a = &req->a;
    char buf[180];
    int zero = 0;

    __asm__ ("" : "+r" (zero) : "r" (req));
    if (req->a.reason > 6 || a->mode > 5) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (GPhoneJob_GetState(d->job) != 0)
        return;
    sprintf(d->cmd, s_ccfc, a->mode, req->a.reason);
    if (req->a.reason == 3) {
        if (a->mode != 2)
            a->time = zero;
        sprintf(buf, s_number, a->number);
        StarRec_PAL_strcat(d->cmd, buf);
        if (a->type != 0) {
            sprintf(buf, s_type, a->type);
            StarRec_PAL_strcat(d->cmd, buf);
            if (a->time != 0) {
                sprintf(buf, s_typeTime, a->time);
                StarRec_PAL_strcat(d->cmd, buf);
            }
        } else if (a->time != 0) {
            sprintf(buf, s_time, a->time);
            StarRec_PAL_strcat(d->cmd, buf);
        }
    } else if (a->type != 0) {
        sprintf(buf, s_time, a->type);
        StarRec_PAL_strcat(d->cmd, buf);
    }
    StarRec_PAL_strcat(d->cmd, s_end);
    if (a->reason == 2 && a->type == 0) {
        if (a->mode == 4)
            StarRec_PAL_strcpy(d->cmd, s_atd2);
        else if (a->mode == 5)
            StarRec_PAL_strcpy(d->cmd, s_atd4);
    }
    if (GPhoneJob_Start(d->job, d->cmd, 10, 0, 40000, AC75_ReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
