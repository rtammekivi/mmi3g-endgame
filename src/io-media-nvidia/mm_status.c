/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 MmStatus=0x08086a00 */
struct mm_filter {
    int type;
    int pad[4];
    void *aoi;
};

struct mm_graph {
    int type;
    char *name;
    int count;
    struct mm_filter **filters;
    int pad[3];
    unsigned state;
};

struct mm_ctl_ops {
    int pad[4];
    unsigned (*status)(void *o);
};

extern const char str_control[] __asm__("s_082a2248");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);

unsigned MmStatus(struct mm_graph *g)
{
    unsigned status = 1;
    int total;
    int other;
    int i;
    struct mm_filter *f;
    struct mm_ctl_ops *ops;
    int err, n4, n8, n16, n32, n64, n128;

    if (g == 0)
        return status;
    if (g->type == 1) {
        total = 0;
        err = 0;
        n4 = 0;
        n8 = 0;
        n16 = 0;
        n32 = 0;
        n64 = 0;
        n128 = 0;
        other = 0;
        for (i = 0; i < g->count; i++) {
            f = g->filters[i];
            ops = AoGetInterface(f->aoi, str_control, 101, 0);
            if (ops) {
                total++;
                status = ops->status(f);
                if (status - 1 < 2) {
                    err = 1;
                    break;
                }
                if (status == 4)
                    n4++;
                else if (status == 8)
                    n8++;
                else if (status == 16)
                    n16++;
                else if (status == 32)
                    n32++;
                else if (status == 64)
                    n64++;
                else if (status == 128)
                    n128++;
                else if (status > 255)
                    other++;
            }
        }
        if (total == 0)
            return 16;
        if (other) {
            status = 0x100;
            if (n128)
                status -= 128;
        } else if (n4 == total)
            status = 4;
        else if (n16 == total)
            status = 16;
        else if (n64 == total)
            status = 64;
        else if (n8)
            status = 8;
        else if (n32)
            status = 32;
        if (err)
            status = 1;
        if (status > 255 && g->state > 256)
            status = g->state;
    } else if (g->type == 2) {
        ops = AoGetInterface(((struct mm_filter *)g)->aoi, str_control, 101, 0);
        if (ops)
            status = ops->status(g);
    }
    return status;
}
