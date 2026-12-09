typedef struct {
    char pad[36];
    void *f24;
    void *f28;
} Ctx;

extern int fn_1ef78(void *a, void *b, int c) __asm__("FUN_0001ef78");
extern int fn_1efe4(void *a, void *b, int c) __asm__("FUN_0001efe4");
extern int fn_1f054(void *a, void *b, int c) __asm__("FUN_0001f054");

int dispatch_call2(int a, unsigned type, Ctx *c)
{
    int ret;

    switch (type) {
    case 6:
        ret = fn_1ef78(c->f28, c->f24, a);
        break;
    case 4:
        ret = fn_1efe4(c->f28, c->f24, a);
        break;
    case 2:
        ret = fn_1f054(c->f28, c->f24, a);
        break;
    default:
        ret = 0x301;
    }
    return ret;
}
