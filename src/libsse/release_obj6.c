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

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");

int release_obj6(void *a, Obj **p, Aux **q)
{
    Aux *t;
    Obj *o;
    int i;

    if (q != 0 && (t = *q) != 0) {
        fn_27180(a, t->f8);
        fn_27180(a, t->f12);
        fn_27180(a, t->f16);
        fn_27180(a, t->f20);
        fn_27180(a, t->f24);
        fn_27180(a, t->f28);
        fn_27180(a, t->f32);
        fn_27180(a, t->f4);
        fn_27180(a, t);
        *q = 0;
    }
    if (p != 0 && *p != 0) {
        o = *p;
        if ((*p)->sub.f8 != 0) {
            for (i = 0; i < 32; i++)
                fn_27180(a, o->sub.f8[i]);
            fn_27180(a, o->sub.f8);
        }
        fn_27180(a, o->f16);
        fn_27180(a, o);
        *p = 0;
    }
    return 0;
}
