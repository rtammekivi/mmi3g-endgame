/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Mds {
    unsigned int open : 1;
    unsigned int pending : 1;
    unsigned int dialing : 1;
    unsigned int ussdAbort : 1;
    unsigned int : 28;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    struct GPhoneReq req;
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Mds_UssdAbortDone(struct Mds *d, unsigned int status) __asm__("FUN_08179498");

void Mds_UssdAbortDone(struct Mds *d, unsigned int status)
{
    GPhoneSrv_Dispatch(d->srv, &d->req, 1, 0);
    d->ussdAbort = 0;
}
