typedef struct Entry {
    int from;
    int lower;
    int upper;
    unsigned int flags;
} Entry;

typedef struct Table {
    int n;
    Entry *e;
} Table;

extern void *memcpy(void *d, const void *s, unsigned int n);

int Unicode_Data_Compactize(Table *t)
{
    int out = 0;
    int run = 0;
    int i = 0;
    Entry a;
    Entry b;
    int step;
    int same;

    while (i < t->n) {
        same = 0;
        step = 1;
        if (i < t->n - 1) {
            memcpy(&a, &t->e[i], 16);
            memcpy(&b, &t->e[i + 1], 16);
            if (b.from == a.from + 1 && b.flags == a.flags && b.upper == a.upper && b.lower == a.lower && (b.flags & 3) == 0)
                same = 1;
        }
        if (same != 0 && run == 0) {
            run = 1;
            t->e[i].flags |= 1;
        } else if (same != 0 && run != 0)
            step = 0;
        else if (same == 0 && run != 0) {
            run = 0;
            t->e[i].flags |= 2;
        }
        memcpy(&t->e[out], &t->e[i++], 16);
        out += step;
    }
    t->n = out;
    return 0;
}
