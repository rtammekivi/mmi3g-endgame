/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fpcc-struct-return */
/* asmtree-syms: _ZdlPv=0x08045420 */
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

struct map_ret {
    struct map_node *n;
};

struct map_pair {
    struct map_node *n;
    int ok;
};

struct nv_mixer_if {
    const void *vt;
};

struct map {
    struct map_node *header;
    unsigned count;
};

extern const char nv_mixer_if_vt[] __asm__("d_082a60c0");

void _ZdlPv(void *p);

struct map_pair map_insert_unique(struct map *t, const unsigned *v) __asm__("FUN_080a5580");
int nv_mixer_if_5640(void);
int nv_mixer_if_5660(void);
int nv_mixer_unsup_5680(void);
int nv_mixer_unsup_56a0(void);
int nv_mixer_unsup_56c0(void);
int nv_mixer_unsup_56e0(void);
int nv_mixer_unsup_5700(void);
int nv_mixer_unsup_5720(void);
int nv_mixer_unsup_5740(void);
int nv_mixer_unsup_5760(void);
int nv_mixer_unsup_5780(void);
int nv_mixer_unsup_57a0(void);
int nv_mixer_unsup_57c0(void);
int nv_mixer_unsup_57e0(void);
int nv_mixer_unsup_5800(void);
int nv_mixer_unsup_5820(void);
void nv_mixer_if_dtor(struct nv_mixer_if *o);
void nv_mixer_if_dtor_del(struct nv_mixer_if *o);
void map_it_dec(struct map_it *it) __asm__("FUN_080a5880");
struct map_ret map_insert(struct map *t, struct map_node *x, struct map_node *y, const unsigned *v) __asm__("FUN_080a5920");

static inline _Bool key_less(unsigned a, unsigned b)
{
    return a < b;
}

struct map_pair map_insert_unique(struct map *t, const unsigned *v)
{
    struct map_node *y = t->header;
    struct map_node *x = y->parent;
    _Bool comp = 1;
    struct map_it j, b;

    while (x != 0) {
        y = x;
        comp = key_less(*v, x->key);
        x = comp ? x->left : x->right;
    }
    j.n[0] = y;
    if (comp) {
        b.n[0] = t->header->left;
        if (j.n[0] == b.n[0])
            goto ins;
        map_it_dec(&j);
    }
    if (!key_less(j.n[0]->key, *v))
        return (struct map_pair){ j.n[0], 0 };
ins:
    return (struct map_pair){ map_insert(t, x, y, v).n, 1 };
}

int nv_mixer_if_5640(void)
{
    return 1;
}

int nv_mixer_if_5660(void)
{
    return 1;
}

int nv_mixer_unsup_5680(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_56a0(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_56c0(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_56e0(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_5700(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_5720(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_5740(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_5760(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_5780(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_57a0(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_57c0(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_57e0(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_5800(void)
{
    return 0x8000000c;
}

int nv_mixer_unsup_5820(void)
{
    return 0x8000000c;
}

void nv_mixer_if_dtor(struct nv_mixer_if *o)
{
    o->vt = nv_mixer_if_vt;
}

void nv_mixer_if_dtor_del(struct nv_mixer_if *o)
{
    o->vt = nv_mixer_if_vt;
    _ZdlPv(o);
}
