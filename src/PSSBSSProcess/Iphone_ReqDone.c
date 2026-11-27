/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct Iphone {
    unsigned int f0 : 1;
    unsigned int pending : 1;
    unsigned int : 30;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x58 - 0x18];
    struct GPhoneParam param;
    char pad94[0x248 - 0x94];
    char job[0x344 - 0x248];
    unsigned int line;
    char pad350[0x3d4 - 0x348];
    char ind[4];
};

int GPhoneJob_GetId(void *j) __asm__("FUN_081673e0");
int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_SetLineState(struct GPhoneSrv *s, unsigned int line, unsigned int state) __asm__("FUN_0815af64");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Iphone_ReqDone(struct Iphone *h, unsigned int status) __asm__("FUN_08199e74");
int GPhoneJob_Start(void *j, char *cmd, unsigned int arg, unsigned int delay, unsigned int timeout, void (*cb)(struct Iphone *h, unsigned int status), struct Iphone *h) __asm__("FUN_081672e4");

void Iphone_ReqDone(struct Iphone *h, unsigned int status)
{
    void *job = h->job;
    struct GPhoneReq *req = &h->req;

    if (GPhoneJob_GetId(job) == 0) {
        if (h->pending) {
            h->pending = 0;
            GPhoneInd_AtStart(h->ind);
        }
        GPhoneSrv_Complete(h->srv, req, &h->param);
    } else {
        if (status != 0)
            GPhoneSrv_SetLineState(h->srv, h->line, 0);
        switch (status) {
        case 0:
            if (GPhoneJob_Start(job, 0, 500, 5000, 1000, Iphone_ReqDone, h) != 0)
                GPhoneSrv_Complete(h->srv, req, &h->param);
            else
                h->pending = 1;
            break;
        case 1:
            GPhoneSrv_Dispatch(h->srv, req, 3, 0);
            break;
        case 2:
            GPhoneSrv_Dispatch(h->srv, req, 5, 0);
            break;
        default:
            GPhoneSrv_Dispatch(h->srv, req, 5, 0);
            break;
        }
        GPhoneInd_AtStart(h->ind);
    }
}
