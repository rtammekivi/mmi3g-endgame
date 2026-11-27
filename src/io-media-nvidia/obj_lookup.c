/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: memcmp=0x08045828 */
struct mm_object {
    char pad[0x60];
    unsigned namelen;
    char *name;
};

struct mm_registry {
    char pad[0x28];
    unsigned count;
    char pad1[0x70 - 0x2c];
    struct mm_object **table;
};

int memcmp(const void *a, const void *b, unsigned n);

struct mm_object *obj_lookup(struct mm_registry *r, const char *name, unsigned len) __asm__("FUN_0807cb00");

struct mm_object *obj_lookup(struct mm_registry *r, const char *name, unsigned len)
{
    unsigned n = r->count;
    struct mm_object **p;
    struct mm_object *o;

    if (n) {
        p = r->table;
        do {
            o = *p++;
            if (o && o->namelen == len && memcmp(o->name, name, len) == 0)
                return o;
        } while (--n);
    }
    return 0;
}
