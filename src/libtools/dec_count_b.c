typedef struct CntB {
    int w0;
    int count;
} CntB;

extern char *get_rec_b(CntB *p) __asm__("FUN_000170a4");

int dec_count_b(CntB *p) __asm__("FUN_00017868");

int dec_count_b(CntB *p)
{
    char *q;

    if (p == 0)
        return -4;
    q = get_rec_b(p);
    if (q != 0 && q[8] == 1) {
        q[8] = 2;
        p->count--;
        return 0;
    }
    return -1;
}
