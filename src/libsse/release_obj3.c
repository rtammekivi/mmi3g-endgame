typedef struct {
    char pad[316];
    struct {
        char pad[44];
        void **f44;
    } sub;
} Obj;

typedef struct {
    char pad[4];
    void *f4;
} Aux;

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");

int release_obj3(void *a, Obj **p, Aux **q)
{
    Obj *o, *t;
    int i;

    if (p != 0 && (t = *p) != 0) {
        o = t;
        if (t->sub.f44 != 0) {
            for (i = 0; i < 32; i++)
                fn_27180(a, o->sub.f44[i]);
            fn_27180(a, o->sub.f44);
        }
        fn_27180(a, o);
        *p = 0;
    }
    if (q != 0 && *q != 0) {
        fn_27180(a, (*q)->f4);
        fn_27180(a, *q);
        *q = 0;
    }
    return 0;
}
