/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct GsmSia {
    char pad0[0x830];
    char cnum[4];
};

void GsmSia_OwnNumberDone(struct GsmSia *d, unsigned int status) __asm__("FUN_0817ddb8");
void FUN_081a60b8(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct GsmSia *, unsigned int), struct GsmSia *d) __asm__("FUN_081a60b8");

void GsmSia_GetOwnNumber(struct GsmSia *d, struct GPhoneReq *req) __asm__("FUN_0817dff8");

void GsmSia_GetOwnNumber(struct GsmSia *d, struct GPhoneReq *req)
{
    FUN_081a60b8(d->cnum, req, 500, 15000, GsmSia_OwnNumberDone, d);
}
