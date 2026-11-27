/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_id_ent {
    int key;
    int val;
};

extern unsigned d_08375198;
extern struct nv_id_ent d_0837519c[];

struct nv_trace;

int nv_id_map(int id) __asm__("FUN_080a2900");
void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080a2960");
void nv_trace_vprint(struct nv_trace *t, int level, const char *fmt, __builtin_va_list ap) __asm__("FUN_080a29e0");

int nv_id_map(int id)
{
    unsigned i;
    int r = 0;

    if (id < 48)
        for (i = 0; i < d_08375198; i++)
            if (d_0837519c[i].key == id) {
                r = d_0837519c[i].val;
                break;
            }
    return r;
}

void nv_trace_print(struct nv_trace *t, int level, const char *fmt, ...)
{
    __builtin_va_list ap;

    __builtin_va_start(ap, fmt);
    {
        __builtin_va_list aq = ap;
        nv_trace_vprint(t, level, fmt, aq);
    }
}
