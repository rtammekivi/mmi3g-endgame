/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp {
    char pad0[0x6f0];
    char pb[4];
};

void GPhonePb_ReadTest(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a42f0");

void Hfp_PbReadTest(struct Hfp *d, struct GPhoneReq *req) __asm__("FUN_0817052c");

void Hfp_PbReadTest(struct Hfp *d, struct GPhoneReq *req)
{
    GPhonePb_ReadTest(d->pb, req, 0, 0, 0);
}
