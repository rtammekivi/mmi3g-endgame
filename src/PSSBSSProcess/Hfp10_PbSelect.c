/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp10 {
    char pad0[0x7f8];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void Hfp10_PbSelect(struct Hfp10 *h, struct GPhoneReq *req) __asm__("FUN_081722f4");

void Hfp10_PbSelect(struct Hfp10 *h, struct GPhoneReq *req)
{
    GPhonePb_Select(h->pb, req, 0, 0);
}
