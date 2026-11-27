/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotV3Hfp {
    char pad0[0x7e0];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void MotV3Hfp_PbSelect(struct MotV3Hfp *d, struct GPhoneReq *req) __asm__("FUN_0818f208");

void MotV3Hfp_PbSelect(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    GPhonePb_Select(d->pb, req, 0, 0);
}
