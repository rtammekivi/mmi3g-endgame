/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10Clcc {
    char pad0[0xa28];
    char pb[4];
};

void GPhonePb_ReadTest(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a42f0");

void Hfp10Clcc_PbReadTest(struct Hfp10Clcc *d, struct GPhoneReq *req) __asm__("FUN_08197a74");

void Hfp10Clcc_PbReadTest(struct Hfp10Clcc *d, struct GPhoneReq *req)
{
    GPhonePb_ReadTest(d->pb, req, 0, 0, 0);
}
