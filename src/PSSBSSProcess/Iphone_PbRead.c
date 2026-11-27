/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Iphone {
    char pad0[0x7ec];
    char pb[4];
};

void GPhonePb_Read(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a44f4");

void Iphone_PbRead(struct Iphone *d, struct GPhoneReq *req) __asm__("FUN_0819ab08");

void Iphone_PbRead(struct Iphone *d, struct GPhoneReq *req)
{
    GPhonePb_Read(d->pb, req, 0, 0, 0);
}
