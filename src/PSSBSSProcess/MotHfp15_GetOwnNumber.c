/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct MotHfp15 {
    char pad0[0x878];
    char cnum[4];
};

void MotHfp15_OwnNumberDone(struct MotHfp15 *d, unsigned int status) __asm__("FUN_08193ab0");
void FUN_081a60b8(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct MotHfp15 *, unsigned int), struct MotHfp15 *d) __asm__("FUN_081a60b8");

void MotHfp15_GetOwnNumber(struct MotHfp15 *d, struct GPhoneReq *req) __asm__("FUN_08193d14");

void MotHfp15_GetOwnNumber(struct MotHfp15 *d, struct GPhoneReq *req)
{
    FUN_081a60b8(d->cnum, req, 500, 15000, MotHfp15_OwnNumberDone, d);
}
