/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nvma_obj;
struct nvma_dev {
    char pad0[0x8e0];
    nvma_obj *objs;
};

struct nvma_obj {
    int type;
    nvma_dev *owner;
    nvma_obj *next;
    nvma_obj *prev;
};

struct nvma_ops {
    void *pad0[9];
    int (*op9)(void *a, void *b, void *c, void *d);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

int nvma_object_destroy_type(nvma_obj *o) __asm__("FUN_08151c60");

int nvma_op9(void *a, void *b, void *c, void *d) __asm__("FUN_08151f80");
int nvma_op9(void *a, void *b, void *c, void *d)
{
    return nvma_ops_obj.op9(a, b, c, d);
}

int nvma_object_destroy(nvma_obj *o) __asm__("FUN_08151fa0");
int nvma_object_destroy(nvma_obj *o)
{
    return nvma_object_destroy_type(o);
}

void nvma_object_init(nvma_obj *o) __asm__("FUN_08151fc0");
void nvma_object_init(nvma_obj *o)
{
    nvma_dev *d = o->owner;
    o->next = d->objs;
    o->prev = 0;
    d->objs = o;
    if (o->next)
        o->next->prev = o;
}

void nvma_object_term(nvma_obj *o) __asm__("FUN_08151fe0");
void nvma_object_term(nvma_obj *o)
{
    nvma_obj *n = o->next;
    nvma_dev *d = o->owner;
    if (n)
        n->prev = o->prev;
    if (o->prev)
        o->prev->next = n;
    else
        d->objs = n;
    o->next = 0;
    o->prev = 0;
}

struct nvma_slot {
    int a;
    int b;
    int c;
    int d;
};

struct nvma_ctx {
    char pad0[84];
    int seq;
    char pad1[0x30f - 88];
    unsigned char used[256];
    char pad2[0x410 - 0x30f - 256];
    nvma_slot *slots;
};

int nvma_next_seq(nvma_ctx *c) __asm__("FUN_08152020");
int nvma_next_seq(nvma_ctx *c)
{
    return c->seq++;
}

int nvma_slot_alloc(nvma_ctx *c) __asm__("FUN_08152040");
int nvma_slot_alloc(nvma_ctx *c)
{
    int i;

    for (i = 0; i < 256; i++) {
        if (!c->used[i]) {
            c->used[i] = 1;
            c->slots[i].a = 0;
            return i;
        }
    }
    return -1;
}

void nvma_slot_free(nvma_ctx *c, int i) __asm__("FUN_081520a0");
void nvma_slot_free(nvma_ctx *c, int i)
{
    c->used[i] = 0;
}
