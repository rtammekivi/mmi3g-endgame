/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Hfp15 {
    char pad0[0x898];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void Hfp15_PbSelect(struct Hfp15 *d, struct GPhoneReq *req) __asm__("FUN_0818c4b4");

void Hfp15_PbSelect(struct Hfp15 *d, struct GPhoneReq *req)
{
    GPhonePb_Select(d->pb, req, 0, 0);
}
