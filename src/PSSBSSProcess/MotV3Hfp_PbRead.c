/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotV3Hfp {
    char pad0[0x7e0];
    char pb[4];
};

void GPhonePb_Read(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a44f4");

void MotV3Hfp_PbRead(struct MotV3Hfp *d, struct GPhoneReq *req) __asm__("FUN_0818f1b8");

void MotV3Hfp_PbRead(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    GPhonePb_Read(d->pb, req, 0, 0, 0);
}
