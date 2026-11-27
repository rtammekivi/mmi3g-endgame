/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct GsmSia {
    char pad0[0xa68];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void GsmSia_PbSelect(struct GsmSia *d, struct GPhoneReq *req) __asm__("FUN_0817e740");

void GsmSia_PbSelect(struct GsmSia *d, struct GPhoneReq *req)
{
    GPhonePb_Select(d->pb, req, 0, 0);
}
