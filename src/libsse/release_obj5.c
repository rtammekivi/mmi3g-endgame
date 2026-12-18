typedef struct {
    int f0;
    int f4;
    int f8;
    int f12;
    int f16;
    char pad[24 - 20];
    int f24;
    char pad2[124 - 28];
    struct {
        char pad[32];
        void **f32;
    } sub;
} Obj;

extern void pool_free(void *a, void *b);

int release_obj5(void *a, Obj **p, int **q)
{
    int i;
    Obj *o;

    if (q != 0 && *q != 0) {
        pool_free(a, (void *)**q);
        pool_free(a, *q);
        *q = 0;
    }
    if (p != 0 && *p != 0) {
        o = *p;
        if ((*p)->sub.f32 != 0) {
            for (i = 0; i < 32; i++)
                pool_free(a, o->sub.f32[i]);
            pool_free(a, o->sub.f32);
        }
        pool_free(a, (void *)o->f24);
        pool_free(a, (void *)o->f8);
        pool_free(a, (void *)o->f4);
        pool_free(a, (void *)o->f0);
        pool_free(a, (void *)o->f12);
        pool_free(a, (void *)o->f16);
        pool_free(a, o);
        *p = 0;
    }
    return 0;
}
