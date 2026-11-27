/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct N3230 {
    char pad0[0x318];
    char call[4];
};

void N3230_ReqDone(struct N3230 *d, unsigned int status) __asm__("FUN_08174670");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct N3230 *, unsigned int), struct N3230 *d) __asm__("FUN_081a1cac");

void N3230_StartCallReq(struct N3230 *d, struct GPhoneReq *req) __asm__("FUN_0817485c");

void N3230_StartCallReq(struct N3230 *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, N3230_ReqDone, d);
}
