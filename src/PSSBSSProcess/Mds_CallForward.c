/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MdsCcfc {
    unsigned int reason;
    unsigned int mode;
    int type;
    char *number;
    int fwd;
    int time;
};

struct GPhoneReq {
    int id;
    int code;
    struct MdsCcfc a;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x3d8 - 0x8];
    char job[0x20];
    char cmd[4];
};

extern const char s_ccfc[] __asm__("s_08356ebc");
extern const char s_number[] __asm__("d_08356eca+2");
extern const char s_c1[] __asm__("d_08356eca+6");
extern const char s_c2[] __asm__("s_08356ed4");
extern const char s_c3[] __asm__("s_08356edc");
extern const char s_end[] __asm__("d_08356ee2+2");
extern const char s_atd2[] __asm__("s_08356ee8");
extern const char s_atd4[] __asm__("s_08356ef4");

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneJob_GetState(void *j) __asm__("FUN_081673f6");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout,
                    void (*cb)(struct Mds *d, unsigned int status), struct Mds *d) __asm__("FUN_081672e4");
int sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *StarRec_PAL_strcat(char *dst, const char *src) __asm__("FUN_080468b4");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
void Mds_ReqDone(struct Mds *d, unsigned int status) __asm__("FUN_08178cf4");

void Mds_CallForward(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179f48");

void Mds_CallForward(struct Mds *d, struct GPhoneReq *req)
{
    struct MdsCcfc *a = &req->a;
    char buf[180];
    int zero = 0;

    __asm__ ("" : "+r" (zero));
    if (req->a.reason > 6) {
        GPhoneSrv_Dispatch(d->srv, req, 4, 0);
        return;
    }
    if (a->mode > 5) {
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
        if (a->fwd != 0) {
            sprintf(buf, s_c1, a->fwd);
            StarRec_PAL_strcat(d->cmd, buf);
            if (a->type != 0) {
                sprintf(buf, s_c1, a->type);
                StarRec_PAL_strcat(d->cmd, buf);
                if (a->time != 0) {
                    sprintf(buf, s_c1, a->time);
                    StarRec_PAL_strcat(d->cmd, buf);
                }
            } else if (a->time != 0) {
                sprintf(buf, s_c2, a->time);
                StarRec_PAL_strcat(d->cmd, buf);
            }
        } else if (a->type != 0) {
            sprintf(buf, s_c2, a->type);
            StarRec_PAL_strcat(d->cmd, buf);
            if (a->time != 0) {
                sprintf(buf, s_c1, a->time);
                StarRec_PAL_strcat(d->cmd, buf);
            }
        } else if (a->time != 0) {
            sprintf(buf, s_c3, a->time);
            StarRec_PAL_strcat(d->cmd, buf);
        }
    } else if (a->type != 0) {
        sprintf(buf, s_c3, a->type);
        StarRec_PAL_strcat(d->cmd, buf);
    }
    StarRec_PAL_strcat(d->cmd, s_end);
    if (a->reason == 2 && a->type == 0) {
        if (a->mode == 4)
            StarRec_PAL_strcpy(d->cmd, s_atd2);
        else if (a->mode == 5)
            StarRec_PAL_strcpy(d->cmd, s_atd4);
    }
    if (GPhoneJob_Start(d->job, d->cmd, 10, 0, 40000, Mds_ReqDone, d) != 0)
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
}
