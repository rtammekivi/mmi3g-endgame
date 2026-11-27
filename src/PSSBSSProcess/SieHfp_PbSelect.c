/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct SieHfp {
    char pad0[0x828];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void SieHfp_PbSelect(struct SieHfp *d, struct GPhoneReq *req) __asm__("FUN_08189534");

void SieHfp_PbSelect(struct SieHfp *d, struct GPhoneReq *req)
{
    GPhonePb_Select(d->pb, req, 0, 0);
}
