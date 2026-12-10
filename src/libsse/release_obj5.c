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

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");

int release_obj5(void *a, Obj **p, int **q)
{
    int i;
    Obj *o;

    if (q != 0 && *q != 0) {
        fn_27180(a, (void *)**q);
        fn_27180(a, *q);
        *q = 0;
    }
    if (p != 0 && *p != 0) {
        o = *p;
        if ((*p)->sub.f32 != 0) {
            for (i = 0; i < 32; i++)
                fn_27180(a, o->sub.f32[i]);
            fn_27180(a, o->sub.f32);
        }
        fn_27180(a, (void *)o->f24);
        fn_27180(a, (void *)o->f8);
        fn_27180(a, (void *)o->f4);
        fn_27180(a, (void *)o->f0);
        fn_27180(a, (void *)o->f12);
        fn_27180(a, (void *)o->f16);
        fn_27180(a, o);
        *p = 0;
    }
    return 0;
}
