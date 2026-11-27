/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AC75Slot {
    int id;
    int code;
    void *arg;
    char padc[0x4c - 0xc];
};

struct AC75 {
    char pad0[0x28];
    struct AC75Slot slot[2];
    char padc0[0x66c - 0xc0];
    char job[2][32];
    char pad6ac[0x1324 - 0x6ac];
    char lock[4];
};

int FUN_081a64a8(void *l, char **p, struct AC75Slot *slot, void *job, int *status) __asm__("FUN_081a64a8");

void AC75_UrcClck(struct AC75 *d, char **p, int *status, unsigned int ch) __asm__("FUN_0816bda8");

void AC75_UrcClck(struct AC75 *d, char **p, int *status, unsigned int ch)
{
    FUN_081a64a8(d->lock, p, &d->slot[ch], d->job[ch], status);
}
