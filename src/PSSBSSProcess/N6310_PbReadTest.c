/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N6310 {
    char pad0[0x764];
    char pb[4];
};

void GPhonePb_ReadTest(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a42f0");

void N6310_PbReadTest(struct N6310 *d, struct GPhoneReq *req) __asm__("FUN_081774c0");

void N6310_PbReadTest(struct N6310 *d, struct GPhoneReq *req)
{
    GPhonePb_ReadTest(d->pb, req, 0, 0, 0);
}
