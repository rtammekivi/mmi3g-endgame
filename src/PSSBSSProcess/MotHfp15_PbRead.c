/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotHfp15 {
    char pad0[0xa34];
    char pb[4];
};

void GPhonePb_Read(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a44f4");

void MotHfp15_PbRead(struct MotHfp15 *d, struct GPhoneReq *req) __asm__("FUN_081944d4");

void MotHfp15_PbRead(struct MotHfp15 *d, struct GPhoneReq *req)
{
    GPhonePb_Read(d->pb, req, 0, 0, 0);
}
