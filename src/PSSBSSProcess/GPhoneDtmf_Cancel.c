/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq {
    int id;
    unsigned int code;
    char *arg;
};

struct GPhoneDtmf {
    void *srv;
    void *job;
    unsigned int delay;
    unsigned int timeout;
    struct GPhoneReq *req;
    int idx;
    char cmd[16];
};

int GPhoneSrv_Dispatch(void *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

int GPhoneDtmf_Cancel(struct GPhoneDtmf *d) __asm__("FUN_081a5694");

int GPhoneDtmf_Cancel(struct GPhoneDtmf *d)
{
    if (d->req != 0 && d->req->id != 0)
        GPhoneSrv_Dispatch(d->srv, d->req, 1, 0);
    return 0;
}
