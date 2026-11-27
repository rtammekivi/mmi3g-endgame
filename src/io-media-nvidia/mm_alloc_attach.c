/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: AoGetInterface=0x08045c84 */
struct mm_filter {
    int pad[5];
    void *aoi;
};

struct mm_channel {
    char pad[0x470];
    struct mm_filter *filter;
};

struct mm_link {
    char pad[0x430];
    unsigned in_flags;
    unsigned out_flags;
};

struct mm_buf {
    void *ptr;
    void *ops;
};

extern const char str_allocator[] __asm__("s_082a2214");

void *AoGetInterface(void *aoi, const char *name, int ver, int x);
int link_alloc(struct mm_buf *b, struct mm_channel *out, struct mm_channel *in, struct mm_link *l) __asm__("FUN_08085720");

int link_alloc(struct mm_buf *b, struct mm_channel *out, struct mm_channel *in, struct mm_link *l)
{
    if (b == 0 || out == 0 || in == 0 || l == 0)
        return 22;
    if (l->out_flags & 8) {
        if (b->ops)
            goto busy;
        if ((b->ops = AoGetInterface(out->filter->aoi, str_allocator, 100, 0)) == 0)
            return 0xfa0;
    }
    if (l->in_flags & 8) {
        if (b->ops)
            goto busy;
        if ((b->ops = AoGetInterface(in->filter->aoi, str_allocator, 100, 0)) == 0)
            return 0xfa0;
    }
    if (0) {
    busy:
        return 0xfa7;
    }
    return 0;
}
