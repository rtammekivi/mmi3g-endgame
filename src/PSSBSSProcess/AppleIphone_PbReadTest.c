/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AppleIphone {
    char pad0[0xa24];
    char pb[4];
};

void GPhonePb_ReadTest(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a42f0");

void AppleIphone_PbReadTest(struct AppleIphone *d, struct GPhoneReq *req) __asm__("FUN_0819d38c");

void AppleIphone_PbReadTest(struct AppleIphone *d, struct GPhoneReq *req)
{
    GPhonePb_ReadTest(d->pb, req, 0, 0, 0);
}
