typedef struct {
    char pad[36];
    void *f24;
} Ctx;

extern int fn_1ef44(void *a, int b) __asm__("FUN_0001ef44");
extern int fn_1efb0(void *a, int b) __asm__("FUN_0001efb0");
extern int fn_1f020(void *a, int b) __asm__("FUN_0001f020");

int dispatch_call(int a, unsigned type, Ctx *c)
{
    int ret;

    switch (type) {
    case 6:
        ret = fn_1ef44(c->f24, a);
        break;
    case 4:
        ret = fn_1efb0(c->f24, a);
        break;
    case 2:
        ret = fn_1f020(c->f24, a);
        break;
    default:
        ret = 0x301;
    }
    return ret;
}
