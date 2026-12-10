typedef struct CntA {
    int w0;
    int count;
} CntA;

extern char *get_rec_a(CntA *p) __asm__("FUN_00016fdc");

int dec_count_a(CntA *p) __asm__("FUN_00017220");

int dec_count_a(CntA *p)
{
    char *q;

    if (p == 0)
        return -4;
    q = get_rec_a(p);
    if (q != 0 && q[8] == 1) {
        q[8] = 2;
        p->count--;
        return 0;
    }
    return -1;
}
