/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;
struct GPhoneParam;

struct GPhoneReq {
    int id;
    int code;
    void *arg;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x124 - 0x8];
    struct GPhoneReq req;
    char pad130[0x170 - 0x130];
    char param[4];
};

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");

void Mds_DataReadDone(struct Mds *d, unsigned int status) __asm__("FUN_08178d88");

void Mds_DataReadDone(struct Mds *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    void *param = d->param;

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
