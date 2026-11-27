/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N6310 {
    char pad0[0x764];
    char pb[4];
};

void GPhonePb_Read(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a44f4");

void N6310_PbRead(struct N6310 *d, struct GPhoneReq *req) __asm__("FUN_08177498");

void N6310_PbRead(struct N6310 *d, struct GPhoneReq *req)
{
    GPhonePb_Read(d->pb, req, 0, 0, 0);
}
