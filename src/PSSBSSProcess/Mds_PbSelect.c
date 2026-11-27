/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xbb8];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void Mds_PbSelect(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179aec");

void Mds_PbSelect(struct Mds *d, struct GPhoneReq *req)
{
    GPhonePb_Select(d->pb, req, 0, 0);
}
