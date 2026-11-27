/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneCsq {
    unsigned int open : 1;
    unsigned int armed : 1;
    unsigned int done : 1;
    unsigned int : 29;
};

int GPhoneCsq_Query(struct GPhoneCsq *c) __asm__("FUN_081a3788");

int GPhoneCsq_Start(struct GPhoneCsq *c, int done) __asm__("FUN_081a3800");

int GPhoneCsq_Start(struct GPhoneCsq *c, int done)
{
    c->armed = 1;
    if (done == 0) {
        GPhoneCsq_Query(c);
        return 0;
    }
    c->done = 1;
    return 0;
}
