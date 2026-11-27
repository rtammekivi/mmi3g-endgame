/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0x5e0];
    char call[4];
};

void Mds_CallReqDone(struct Mds *d, unsigned int status) __asm__("FUN_08179364");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct Mds *, unsigned int), struct Mds *d) __asm__("FUN_081a1cac");

void Mds_StartCallReq(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179924");

void Mds_StartCallReq(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, Mds_CallReqDone, d);
}
