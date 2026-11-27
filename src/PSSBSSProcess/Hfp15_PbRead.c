/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp15 {
    char pad0[0x898];
    char pb[0x8d0 - 0x898];
    int pbTimeout;
};

void GPhonePb_Read(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a44f4");

void Hfp15_PbRead(struct Hfp15 *d, struct GPhoneReq *req) __asm__("FUN_0818c450");

void Hfp15_PbRead(struct Hfp15 *d, struct GPhoneReq *req)
{
    d->pbTimeout = 13000;
    GPhonePb_Read(d->pb, req, 0, 0, 0);
    d->pbTimeout = 5000;
}
