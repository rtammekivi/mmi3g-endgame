/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10Clcc {
    char pad0[0xa28];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void Hfp10Clcc_PbSelect(struct Hfp10Clcc *d, struct GPhoneReq *req) __asm__("FUN_08197a9c");

void Hfp10Clcc_PbSelect(struct Hfp10Clcc *d, struct GPhoneReq *req)
{
    GPhonePb_Select(d->pb, req, 0, 0);
}
