/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N3230 {
    char pad0[0x954];
    char pb[4];
};

void GPhonePb_ReadTest(void *pb, struct GPhoneReq *req, int a, int b, int c) __asm__("FUN_081a42f0");

void N3230_PbReadTest(struct N3230 *d, struct GPhoneReq *req) __asm__("FUN_08174f70");

void N3230_PbReadTest(struct N3230 *d, struct GPhoneReq *req)
{
    GPhonePb_ReadTest(d->pb, req, 0, 0, 0);
}
