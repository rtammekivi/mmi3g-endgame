/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N6310 {
    char pad0[0x764];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void N6310_PbSelect(struct N6310 *h, struct GPhoneReq *req) __asm__("FUN_081774e8");

void N6310_PbSelect(struct N6310 *h, struct GPhoneReq *req)
{
    GPhonePb_Select(h->pb, req, 0, 0);
}
