/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneParam {
    unsigned int type;
    int val;
    char data[52];
};

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct MotV3Hfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
    char pad18[0x58 - 0x18];
    struct GPhoneParam param;
};

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, struct GPhoneParam *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void MotV3Hfp_AtReqDone(struct MotV3Hfp *d, unsigned int status) __asm__("FUN_0818e5fc");

void MotV3Hfp_AtReqDone(struct MotV3Hfp *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    struct GPhoneParam *param = &d->param;

    switch (status) {
    case 0:
        GPhoneSrv_Complete(d->srv, req, param);
        break;
    case 1:
        GPhoneSrv_Dispatch(d->srv, req, 3, 0);
        break;
    case 2:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    default:
        GPhoneSrv_Dispatch(d->srv, req, 5, 0);
        break;
    }
}
