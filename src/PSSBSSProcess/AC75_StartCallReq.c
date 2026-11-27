/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0xd20];
    char calls[4];
};

void AC75_JobReqDone(struct AC75 *d, unsigned int status) __asm__("FUN_0816947c");
void FUN_081a1cac(void *c, void *req, int a, int b, void (*cb)(struct AC75 *, unsigned int), struct AC75 *d) __asm__("FUN_081a1cac");

void AC75_StartCallReq(struct AC75 *d, void *req) __asm__("FUN_081697a4");

void AC75_StartCallReq(struct AC75 *d, void *req)
{
    FUN_081a1cac(d->calls, req, 500, 70000, AC75_JobReqDone, d);
}
