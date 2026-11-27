/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: memset=0x08045954 free=0x08045e64 iofunc_attr_unlock=0x080456d8 */
struct mm_class {
    unsigned short size;
    unsigned char ocb_size;
    unsigned char flags;
};

struct mm_object;

struct mm_registry {
    char pad[0x70];
    struct mm_object **table;
};

struct mm_object {
    char pad[0x58];
    struct mm_registry *reg;
    unsigned index;
    unsigned namelen;
    char *name;
    void (*destroy)(struct mm_object *o);
    const struct mm_class *cls;
};

void *memset(void *p, int c, unsigned n);
void free(void *p);
int iofunc_attr_unlock(void *attr);
void *xmalloc(unsigned n) __asm__("FUN_0807bb00");

void *ocb_calloc(void *ctp, struct mm_object *attr) __asm__("FUN_0807cd40");
void ocb_free(void *ocb) __asm__("FUN_0807cda0");
void obj_unlink(struct mm_object *o) __asm__("FUN_0807cdc0");

void *ocb_calloc(void *ctp, struct mm_object *attr)
{
    unsigned n = attr->cls->ocb_size;
    void *p = xmalloc(n);

    if (p)
        memset(p, 0, n);
    return p;
}

void ocb_free(void *ocb)
{
    free(ocb);
}

void obj_unlink(struct mm_object *o)
{
    struct mm_registry *r = o->reg;

    r->table[o->index] = 0;
    iofunc_attr_unlock(r);
    o->destroy(o);
    free(o);
}
