typedef struct {
    char pad0[380];
    struct {
        char pad[36];
        void *f36;
        void *f40;
        void *f44;
    } sub380;
    char pad1[444 - 380 - 48];
    void *f444;
    char pad2[508 - 448];
    struct {
        char pad[28];
        void *f28;
        void **f32;
    } sub;
} Obj;

extern void pool_free(void *a, void *b);
extern void call_27180(void *a, void *b);

int release_obj7(void *a, Obj **p, void **q)
{
    int i;
    Obj *t, *o;

    if (p != 0 && (t = *p) != 0) {
        o = t;
        if (t->sub.f32 != 0) {
            for (i = 0; i < 32; i++)
                pool_free(a, o->sub.f32[i]);
            pool_free(a, o->sub.f32);
        }
        call_27180(a, o->sub.f28);
        pool_free(a, o->sub380.f36);
        pool_free(a, o->sub380.f40);
        pool_free(a, o->sub380.f44);
        pool_free(a, o->f444);
        pool_free(a, o);
        *p = 0;
    }
    if (q != 0 && *q != 0) {
        pool_free(a, *q);
        *q = 0;
    }
    return 0;
}
