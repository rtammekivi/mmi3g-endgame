typedef struct CodeRange {
    unsigned int first;
    int w4;
    int w8;
    int flags;
} CodeRange;

typedef struct CodeTable {
    int count;
    CodeRange *tab;
} CodeTable;

CodeRange *ud_find(CodeTable *t, unsigned int code) __asm__("FUN_00022690");

CodeRange *ud_find(CodeTable *t, unsigned int code)
{
    int hi = t->count;
    int lo = 0;
    CodeRange *tab;
    CodeRange *e;
    int mid;

    hi--;
    if (hi < 0)
        return 0;
    tab = t->tab;
    for (;;) {
        mid = (lo + hi + 1) >> 1;
        e = tab + mid;
        if (lo == hi)
            break;
        if (e->first > code)
            hi = mid - 1;
        else
            lo = mid;
    }
    if (e->first == code
        || (e->first < code && (e->flags & 1) != 0 && lo < t->count - 1 && (t->tab[lo + 1].flags & 2) != 0))
        return e;
    return 0;
}
