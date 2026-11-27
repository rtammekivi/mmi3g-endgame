/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mot {
    char pad0[0x248];
    char job[0x7ec - 0x248];
    char info[4];
};

void GPhoneInfo_Get(void *info, struct GPhoneReq *req, void *job, int timeout, int retry, int flags) __asm__("FUN_081a59d4");

void Mot_GetDeviceInfo(struct Mot *d, struct GPhoneReq *req) __asm__("FUN_081917b4");

void Mot_GetDeviceInfo(struct Mot *d, struct GPhoneReq *req)
{
    GPhoneInfo_Get(d->info, req, d->job, 450, 3000, 0);
}
