/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Ecall {
    char pad0[0x8b0];
    char ring[0x920 - 0x8b0];
    char timer[4];
};

int FUN_081a34c0(void *r) __asm__("FUN_081a34c0");
void FUN_081a2c94(void *t) __asm__("FUN_081a2c94");

void Ecall_Close(struct Ecall *d) __asm__("FUN_0819f26c");

void Ecall_Close(struct Ecall *d)
{
    FUN_081a34c0(d->ring);
    FUN_081a2c94(d->timer);
}
