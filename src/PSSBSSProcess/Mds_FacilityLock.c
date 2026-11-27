/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneReq;

struct Mds {
    char pad0[0x3d8];
    char job[0x10c4 - 0x3d8];
    char lock[4];
};

int FUN_081a62c4(void *l, struct GPhoneReq *req, void *job, unsigned int delay, unsigned int timeout) __asm__("FUN_081a62c4");

void Mds_FacilityLock(struct Mds *d, struct GPhoneReq *req) __asm__("FUN_08179bb4");

void Mds_FacilityLock(struct Mds *d, struct GPhoneReq *req)
{
    FUN_081a62c4(d->lock, req, d->job, 10, 40000);
}
