typedef struct {
    char pad[4];
    void *f4;
    void *f8;
    void *f12;
    void *f16;
    void *f20;
    void *f24;
    void *f28;
    void *f32;
} Aux;

typedef struct {
    char pad[16];
    void *f16;
    char pad2[124 - 20];
    struct {
        char pad[8];
        void **f8;
    } sub;
} Obj;

extern void pool_free(void *a, void *b);

int release_obj6(void *a, Obj **p, Aux **q)
{
    Aux *t;
    Obj *o;
    int i;

    if (q != 0 && (t = *q) != 0) {
        pool_free(a, t->f8);
        pool_free(a, t->f12);
        pool_free(a, t->f16);
        pool_free(a, t->f20);
        pool_free(a, t->f24);
        pool_free(a, t->f28);
        pool_free(a, t->f32);
        pool_free(a, t->f4);
        pool_free(a, t);
        *q = 0;
    }
    if (p != 0 && *p != 0) {
        o = *p;
        if ((*p)->sub.f8 != 0) {
            for (i = 0; i < 32; i++)
                pool_free(a, o->sub.f8[i]);
            pool_free(a, o->sub.f8);
        }
        pool_free(a, o->f16);
        pool_free(a, o);
        *p = 0;
    }
    return 0;
}
