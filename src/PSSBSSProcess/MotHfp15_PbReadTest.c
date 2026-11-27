/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotHfp15 {
    char pad0[0xa34];
    char pb[4];
};

void GPhonePb_ReadTest(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a42f0");

void MotHfp15_PbReadTest(struct MotHfp15 *d, struct GPhoneReq *req) __asm__("FUN_081944fc");

void MotHfp15_PbReadTest(struct MotHfp15 *d, struct GPhoneReq *req)
{
    GPhonePb_ReadTest(d->pb, req, 0, 0, 0);
}
