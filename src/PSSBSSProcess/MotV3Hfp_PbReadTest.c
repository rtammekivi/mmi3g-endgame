/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotV3Hfp {
    char pad0[0x7e0];
    char pb[4];
};

void GPhonePb_ReadTest(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a42f0");

void MotV3Hfp_PbReadTest(struct MotV3Hfp *d, struct GPhoneReq *req) __asm__("FUN_0818f1e0");

void MotV3Hfp_PbReadTest(struct MotV3Hfp *d, struct GPhoneReq *req)
{
    GPhonePb_ReadTest(d->pb, req, 0, 0, 0);
}
