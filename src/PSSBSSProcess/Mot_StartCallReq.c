/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mot {
    char pad0[0x318];
    char call[4];
};

void Mot_CallReqDone(struct Mot *d, unsigned int status) __asm__("FUN_08190e9c");
void FUN_081a1cac(void *c, struct GPhoneReq *req, int a, int b, void (*cb)(struct Mot *, unsigned int), struct Mot *d) __asm__("FUN_081a1cac");

void Mot_StartCallReq(struct Mot *d, struct GPhoneReq *req) __asm__("FUN_08191058");

void Mot_StartCallReq(struct Mot *d, struct GPhoneReq *req)
{
    FUN_081a1cac(d->call, req, 500, 15000, Mot_CallReqDone, d);
}
