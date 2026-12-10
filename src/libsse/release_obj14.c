typedef struct {
    char pad0[124];
    struct {
        char pad[36];
        void *f36;
        void *f40;
        void *f44;
        void *f48;
        void *f52;
        void *f56;
    } sub124;
    char pad1[188 - 124 - 60];
    struct {
        char pad[32];
        void **f32;
    } sub;
    char pad2[224 - 188 - 36];
    void *f224;
} Obj;

typedef struct {
    void *f0;
} Aux;

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");
extern void call_27180(void *a, void *b);
extern void free_all(void *a, int n, void **arr);
extern int release_obj3(void *a, void *p, void *q);

int release_obj14(void *a, Obj **p, Aux **q)
{
    int i;
    Obj *o, *t;
    Aux *u;

    if (q != 0 && (u = *q) != 0) {
        fn_27180(a, u->f0);
        fn_27180(a, u);
        *q = 0;
    }
    if (p != 0) {
        t = *p;
        if (t == 0)
            return 0;
        o = t;
        if (t->sub.f32 != 0) {
            for (i = 0; i < 32; i++)
                fn_27180(a, o->sub.f32[i]);
            fn_27180(a, o->sub.f32);
        }
        call_27180(a, o->sub124.f56);
        fn_27180(a, o->sub124.f44);
        free_all(a, 2, o->sub124.f40);
        fn_27180(a, o->sub124.f36);
        fn_27180(a, o->sub124.f48);
        fn_27180(a, o->sub124.f52);
        release_obj3(a, (char *)o + 216, (char *)o + 212);
        fn_27180(a, o->f224);
        fn_27180(a, o);
        *p = 0;
    }
    return 0;
}
