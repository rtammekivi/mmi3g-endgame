/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp {
    char pad0[0x6f0];
    char pb[4];
};

void GPhonePb_Read(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a44f4");

void Hfp_PbRead(struct Hfp *d, struct GPhoneReq *req) __asm__("FUN_08170504");

void Hfp_PbRead(struct Hfp *d, struct GPhoneReq *req)
{
    GPhonePb_Read(d->pb, req, 0, 0, 0);
}
