/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75 {
    char pad0[0xc6c];
    char timer[0x111c - 0xc6c];
    char ring[0x1154 - 0x111c];
};

int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
void FUN_08167388(void *t) __asm__("FUN_08167388");

void AC75_Close(struct AC75 *d) __asm__("FUN_08168394");

void AC75_Close(struct AC75 *d)
{
    FUN_081a34c0(d->ring);
    FUN_08167388(d->timer);
}
