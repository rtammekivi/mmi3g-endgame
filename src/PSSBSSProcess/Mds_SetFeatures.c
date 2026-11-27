/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct MdsFeatures {
    unsigned int lo:3;
    unsigned int b3:1;
    unsigned int hi:28;
};

struct GPhoneReq {
    int id;
    int code;
    struct MdsFeatures val;
};

struct Mds {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x1ac - 0x8];
    struct MdsFeatures f1ac;
    int f1b0;
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
int GPhoneSrv_Complete(struct GPhoneSrv *d, struct GPhoneReq *req, void *p) __asm__("FUN_0815b8ec");

void Mds_SetFeatures(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_0817a4c8");

void Mds_SetFeatures(struct Mds *d, struct GPhoneReq *req)
{
    struct MdsFeatures v = req->val;

    d->f1ac = v;
    if (d->f1b0 != 1) {
        if (v.b3)
            d->f1b0 = 3;
        else
            d->f1b0 = 2;
        GPhoneSrv_Complete(d->srv, req, 0);
    } else
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
}
