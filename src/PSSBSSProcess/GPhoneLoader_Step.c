/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneLoaderSeq {
    char pad00[0x10];
    int *cur;
};

struct GPhoneLoaderDev {
    char pad00[0x0c];
    int mode;
};

struct GPhoneLoader {
    unsigned int started : 1;
    unsigned int done : 1;
    unsigned int fE : 1;
    unsigned int fX : 1;
    unsigned int : 28;
    char pad04[0x08 - 0x04];
    unsigned int *size;
    struct GPhoneLoaderDev *dev;
    int a;
    int b;
    int result;
    char timer[0x60 - 0x1c];
    char sem[0x64 - 0x60];
    char mutex[0x188 - 0x64];
    char port[0x1ec - 0x188];
    char thread[0x1fc - 0x1ec];
    struct GPhoneLoaderSeq seq;
};

extern int loader_seq[] __asm__("d_083a0907+70181");

int FUN_081672e4(void *t, int cmd, int a, int b, int c, void (*cb)(struct GPhoneLoader *), struct GPhoneLoader *l) __asm__("FUN_081672e4");
int FUN_08167534(void *s, int n) __asm__("FUN_08167534");

void GPhoneLoader_Begin(struct GPhoneLoader *l, int x) __asm__("FUN_08162978");
void GPhoneLoader_Step(struct GPhoneLoader *l) __asm__("FUN_081629d8");

void GPhoneLoader_Begin(struct GPhoneLoader *l, int x)
{
    struct GPhoneLoaderSeq *q;

    if (x != 0)
        l->fX = 1;
    q = &l->seq;
    q->cur = loader_seq;
    if (FUN_081672e4(l->thread, *q->cur, 1000, 0, 3000, GPhoneLoader_Step, l) == 0)
        q->cur++;
}

void GPhoneLoader_Step(struct GPhoneLoader *l)
{
    struct GPhoneLoaderSeq *q;

    if (l->a == 0 || l->b == 0 || l->result == 0) {
        q = &l->seq;
        if (*q->cur != 0) {
            if (FUN_081672e4(l->thread, *q->cur, 1000, 0, 3000, GPhoneLoader_Step, l) == 0)
                q->cur++;
            goto check;
        }
    }
    l->done = 1;
check:
    if (l->done == 1) {
        if (l->a != 3 && l->fX == 1)
            l->fE = 1;
        if (l->result == 0) {
            if (*l->size > 0x104) {
                if (FUN_08167534(l->sem, 19) != 0)
                    l->result = 3;
            } else if (l->dev->mode == 1) {
                l->result = 2;
            } else if (FUN_08167534(l->sem, 19) != 0) {
                l->result = 1;
            }
        }
    }
}
