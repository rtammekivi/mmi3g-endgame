/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct AC75 {
    char pad0[0x118c];
    char pb[4];
};

void GPhonePb_Delete(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a49ac");

void AC75_PbDelete(struct AC75 *d, struct GPhoneReq *req) __asm__("FUN_08169e20");

void AC75_PbDelete(struct AC75 *d, struct GPhoneReq *req)
{
    GPhonePb_Delete(d->pb, req, 0, 0, 0);
}
