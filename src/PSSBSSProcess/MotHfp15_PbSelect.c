/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotHfp15 {
    char pad0[0xa34];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void MotHfp15_PbSelect(struct MotHfp15 *d, struct GPhoneReq *req) __asm__("FUN_08194524");

void MotHfp15_PbSelect(struct MotHfp15 *d, struct GPhoneReq *req)
{
    GPhonePb_Select(d->pb, req, 0, 0);
}
