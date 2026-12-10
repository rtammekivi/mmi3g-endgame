typedef struct IoFmtEnt {
    int a, b;
} IoFmtEnt;

typedef struct IoFmtH {
    int w0;
    int (*cb)(struct IoFmtH *h, int a, int b, int *out);
    int w8[10];
    int state;
} IoFmtH;

extern IoFmtEnt io_fmt_tab[] __asm__("d_0007efa4") __attribute__((visibility("hidden")));
extern int io_fmt_get(IoFmtH *h, int *idx) __asm__("FUN_0001aa38");

int io_fmt_sync(IoFmtH *h) __asm__("FUN_0001aa90");

int io_fmt_sync(IoFmtH *h)
{
    int rc = 0;
    int v[2];
    IoFmtEnt *e;

    if (h == 0)
        rc = 1;
    else {
        switch (h->state) {
        case 0:
            h->state = 1;
            break;
        case 1:
        case 3:
        case 5:
            break;
        default:
            rc = 10;
            break;
        case 4:
            rc = io_fmt_get(h, v);
            if (rc != 0)
                break;
            e = &io_fmt_tab[v[0]];
            rc = h->cb(h, e->a, e->b, &v[1]);
            if (rc != 0)
                break;
            if (e->b == v[1])
                h->state = 5;
            else
                rc = 10;
            break;
        }
    }
    if ((rc == 0) & (h != 0))
        h->state = 5;
    return rc;
}
