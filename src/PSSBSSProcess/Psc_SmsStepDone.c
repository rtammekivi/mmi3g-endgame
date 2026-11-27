/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Psc {
    unsigned int f0 : 1;
    unsigned int f1 : 1;
    unsigned int f2 : 1;
    unsigned int failed : 1;
    struct GPhoneSrv *srv;
    char pad8[0xc - 0x8];
    struct GPhoneReq req;
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

int Psc_SmsStepDone(struct Psc *d, unsigned int status) __asm__("FUN_08181868");

int Psc_SmsStepDone(struct Psc *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;

    d->failed = status != 0;
    if (req != 0) {
        switch (status) {
        case 0:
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
}
