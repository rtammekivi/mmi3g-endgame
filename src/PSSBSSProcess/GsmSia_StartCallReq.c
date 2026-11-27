/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct GsmSia {
    char pad0[0x390];
    char call[4];
};

void GsmSia_CallReqDone(struct GsmSia *d, unsigned int status) __asm__("FUN_0817ddfc");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct GsmSia *, unsigned int), struct GsmSia *d) __asm__("FUN_081a1cac");

void GsmSia_StartCallReq(struct GsmSia *d, struct GPhoneReq *req) __asm__("FUN_0817e02c");

void GsmSia_StartCallReq(struct GsmSia *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, GsmSia_CallReqDone, d);
}
