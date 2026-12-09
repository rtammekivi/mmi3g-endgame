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

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");
extern void call_27180(void *a, void *b);

int release_obj7(void *a, Obj **p, void **q)
{
    int i;
    Obj *t, *o;

    if (p != 0 && (t = *p) != 0) {
        o = t;
        if (t->sub.f32 != 0) {
            for (i = 0; i < 32; i++)
                fn_27180(a, o->sub.f32[i]);
            fn_27180(a, o->sub.f32);
        }
        call_27180(a, o->sub.f28);
        fn_27180(a, o->sub380.f36);
        fn_27180(a, o->sub380.f40);
        fn_27180(a, o->sub380.f44);
        fn_27180(a, o->f444);
        fn_27180(a, o);
        *p = 0;
    }
    if (q != 0 && *q != 0) {
        fn_27180(a, *q);
        *q = 0;
    }
    return 0;
}
