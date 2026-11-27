/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mot {
    char pad0[0x83c];
    char pb[4];
};

void GPhonePb_Select(void *pb, struct GPhoneReq *req, int a, int b) __asm__("FUN_081a4090");

void Mot_PbSelect(struct Mot *d, struct GPhoneReq *req) __asm__("FUN_08191794");

void Mot_PbSelect(struct Mot *d, struct GPhoneReq *req)
{
    GPhonePb_Select(d->pb, req, 0, 0);
}
