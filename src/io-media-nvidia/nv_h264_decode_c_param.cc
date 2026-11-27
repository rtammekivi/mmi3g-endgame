/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gd_filter {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void Set(int idx, unsigned val);
    virtual void f4();
    virtual void SetUsed(int a, int b);
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void Destroy();
};

struct gd_pic {
    char pad[0x68];
    int a;
    int b;
    unsigned c;
};

struct gd_st {
    gd_pic *pic;
    int used[2];
};

struct gd_dec {
    void *vt;
    void *alloc;
    void *sink;
    char pad0c[0x544 - 12];
    gd_filter *ops;
    char pad548[0x1a08 - 0x548];
    unsigned param[11];
    char pad1a34[0x1c3c - 0x1a34];
    gd_st st;
};

gd_filter *gd_filter_new_a(void *alloc) __asm__("FUN_0824da60");
gd_filter *gd_filter_new_b(void *alloc) __asm__("FUN_0824fe40");
gd_filter *gd_filter_new_c(void *alloc) __asm__("FUN_082523e0");

void gd_set_param(gd_dec *d, unsigned idx, unsigned val) __asm__("FUN_081e7fa0");
void gd_release_ref(gd_dec *d, int idx, int structure) __asm__("FUN_081e81c0");
int gd_cb_nop(gd_dec *d) __asm__("FUN_081e8200");

static inline __attribute__((always_inline)) void gd_new_filter(gd_dec *d, unsigned type)
{
    if (d->ops)
        d->ops->Destroy();
    if (type == 3)
        d->ops = gd_filter_new_a(d->alloc);
    else if (type == 1)
        d->ops = gd_filter_new_b(d->alloc);
    else
        d->ops = gd_filter_new_c(d->alloc);
    for (int j = 0; j <= 10; j++)
        d->ops->Set(j, d->param[j]);
}

void gd_set_param(gd_dec *d, unsigned idx, unsigned val)
{
    if (idx > 10)
        return;
    if (idx == 0) {
        if (d->param[0] == 0 && (val & 1))
            gd_new_filter(d, val);
        else if (val == 0 && (d->param[idx] & 1))
            gd_new_filter(d, val);
    }
    d->param[idx] = val;
    d->ops->Set(idx, val);
    gd_pic *p = d->st.pic;
    if (p) {
        switch (idx) {
        case 0:
            p->a = val != 0;
            break;
        case 2:
            p->c = val;
            break;
        case 7: {
            int on = val != 0;
            p->b = on;
            break;
        }
        }
    }
}

void gd_release_ref(gd_dec *d, int idx, int structure)
{
    if (structure == 2)
        d->st.used[1] &= ~(1 << idx);
    else
        d->st.used[0] &= ~(1 << idx);
    d->ops->SetUsed(d->st.used[0], d->st.used[1]);
}

int gd_cb_nop(gd_dec *d)
{
    return 0;
}
