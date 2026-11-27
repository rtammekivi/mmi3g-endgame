/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrv;

struct GPhoneReq {
    int id;
    int code;
    int arg;
};

struct SieHfp {
    void *phone;
    struct GPhoneSrv *srv;
    char pad8[0x828 - 0x8];
    char pb[4];
};

int GPhoneSrv_Dispatch(struct GPhoneSrv *d, struct GPhoneReq *req, int status, int arg) __asm__("FUN_0815b850");
void GPhonePb_Read(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a44f4");

void SieHfp_PbRead(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_08189394");

void SieHfp_PbRead(struct SieHfp *d, struct GPhoneReq *req)
{
    if (req->arg == 1)
        GPhoneSrv_Dispatch(d->srv, req, 2, 0);
    else
        GPhonePb_Read(d->pb, req, 0, 0, 0);
}
