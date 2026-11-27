/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCreg {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 29;
};

int GPhoneCreg_Query(struct GPhoneCreg *c) __asm__("FUN_081a34c0");

int GPhoneCreg_Start(struct GPhoneCreg *c, int done) __asm__("FUN_081a3538");

int GPhoneCreg_Start(struct GPhoneCreg *c, int done)
{
    c->armed = 1;
    if (done == 0) {
        GPhoneCreg_Query(c);
        return 0;
    }
    c->done = 1;
    return 0;
}
