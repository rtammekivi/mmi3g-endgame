/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AppleIphone {
    char pad0[0xa24];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void AppleIphone_PbSelect(struct AppleIphone *d, struct GPhoneReq *req) __asm__("FUN_0819d3b4");

void AppleIphone_PbSelect(struct AppleIphone *d, struct GPhoneReq *req)
{
    GPhonePb_Select(d->pb, req, 0, 0);
}
