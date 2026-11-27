/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MdsCcwa {
    unsigned int mode;
    unsigned int cls;
};

struct GPhoneReq {
    int id;
    int code;
    struct MdsCcwa a;
};

struct MdsCw {
    int status;
    unsigned int active;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x10 - 0x8];
    struct GPhoneReq req;
    char pad20[0x5c - 0x20];
    char param[0x1c8 - 0x5c];
    struct MdsCw cw[8];
};

int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");
int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_SendData(struct GPhoneSrv *d, int type, void **data, int len) __asm__("FUN_0815b2d0");

void Mds_CallWaitingDone(struct Mds *d, unsigned int status) __asm__("FUN_08178e20");

void Mds_CallWaitingDone(struct Mds *d, unsigned int status)
{
    struct GPhoneReq *req = &d->req;
    void *param = d->param;
    unsigned int i = 0;
    struct MdsCw cw;
    void *ptr;

    switch (status) {
    case 0:
        if (req->a.mode == 2) {
            for (; i < 8; i++) {
                if (d->cw[i].active != 0) {
                    cw.active = d->cw[i].active;
                    cw.status = d->cw[i].status;
                    ptr = &cw;
                    GPhoneSrv_SendData(d->srv, 3, &ptr, sizeof cw);
                }
            }
        }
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
