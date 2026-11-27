/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xbb8];
    char pb[4];
};

void GPhonePb_Delete(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a49ac");

void Mds_PbDelete(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179a44");

void Mds_PbDelete(struct Mds *d, struct GPhoneReq *req)
{
    GPhonePb_Delete(d->pb, req, 0, 0, 0);
}
