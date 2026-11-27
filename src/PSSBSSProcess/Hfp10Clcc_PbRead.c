/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10Clcc {
    char pad0[0xa28];
    char pb[4];
};

void GPhonePb_Read(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a44f4");

void Hfp10Clcc_PbRead(struct Hfp10Clcc *d, struct GPhoneReq *req) __asm__("FUN_08197a4c");

void Hfp10Clcc_PbRead(struct Hfp10Clcc *d, struct GPhoneReq *req)
{
    GPhonePb_Read(d->pb, req, 0, 0, 0);
}
