/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0xbb8];
    char pb[4];
};

int Mds_PbEncodeUcs2(const char *in, char *out, int n) __asm__("FUN_08179758");
void GPhonePb_Write(void *pb, struct GPhoneReq *req, int a, int b, int (*f)(const char *, char *, int), int c) __asm__("FUN_081a4704");

void Mds_PbWrite(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179a6c");

void Mds_PbWrite(struct Mds *d, struct GPhoneReq *req)
{
    GPhonePb_Write(d->pb, req, 0, 0, Mds_PbEncodeUcs2, 0);
}
