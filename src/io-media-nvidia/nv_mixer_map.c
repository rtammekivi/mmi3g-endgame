/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return */
/* asmtree-syms: _ZdaPv=0x08045984 _ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj=0x08045ac8 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

struct map_node {
    int color;
    struct map_node *parent;
    struct map_node *left;
    struct map_node *right;
    unsigned key;
};

struct map_it {
    struct map_node *n[1];
    char z[0];
};

struct map {
    struct map_node *header;
    unsigned count;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");
extern char nv_mixer_obj __asm__("d_08380ef0");

void _ZdaPv(void *p);
void node_free(void *p, unsigned n) __asm__("_ZNSt24__default_alloc_templateILb1ELi0EE10deallocateEPvj");
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");
void nv_mixer_dtor(void *o) __asm__("FUN_080a3980");

void nv_trace_tcf(void) __asm__("FUN_080a53a0");
void nv_mutex_tcf(void);
void nv_mixer_tcf(void) __asm__("FUN_080a5400");
int nv_mixer_unsup_5420(void);
int nv_mixer_unsup_5440(void);
int nv_mixer_unsup_5460(void);
int nv_mixer_unsup_5480(void);
void map_erase(void *t, struct map_node *x) __asm__("FUN_080a54a0");
struct map_it map_find(struct map *t, const unsigned *k) __asm__("FUN_080a5500");

void nv_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

void nv_mixer_tcf(void)
{
    nv_mixer_dtor(&nv_mixer_obj);
}

int nv_mixer_unsup_5420(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_5440(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_5460(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_5480(void)
{
    return 0x8000000c;
}

void map_erase(void *t, struct map_node *x)
{
    while (x != 0) {
        struct map_node *y;

        map_erase(t, x->right);
        y = x->left;
        node_free(x, sizeof(struct map_node));
        x = y;
    }
}

static inline _Bool key_less(unsigned a, unsigned b)
{
    return a < b;
}

struct map_it map_find(struct map *t, const unsigned *k)
{
    struct map_node *y = t->header;
    struct map_node *x = y->parent;
    struct map_it j, e;

    while (x != 0)
        if (!key_less(x->key, *k)) {
            y = x;
            x = x->left;
        } else
            x = x->right;
    j.n[0] = y;
    e.n[0] = t->header;
    if (j.n[0] == e.n[0] || key_less(*k, j.n[0]->key))
        return e;
    return j;
}
