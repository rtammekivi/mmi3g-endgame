typedef struct {
    char pad[44];
    void *f44;
    void *f48;
    char pad2[64 - 52];
    struct {
        void *f0;
        char pad[36 - 4];
        void **f36;
    } sub;
} Obj;

typedef struct {
    void *f0;
} Aux;

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");
extern void call_27180(void *a, void *b);
extern int release_box(void *a, void *pp);
extern int release_box2(void *a, void *pp);
extern int release_obj4(void *a, void *p, void *q);

int release_obj12(void *a, Obj **p, Aux **q)
{
    int i;
    Obj *o, *t;

    if (q != 0 && *q != 0) {
        fn_27180(a, (*q)->f0);
        fn_27180(a, *q);
        *q = 0;
    }
    if (p != 0) {
        t = *p;
        if (t == 0)
            return 0;
        o = t;
        if (t->sub.f36 != 0) {
            for (i = 0; i < 32; i++)
                fn_27180(a, o->sub.f36[i]);
            fn_27180(a, o->sub.f36);
        }
        release_box2(a, (char *)o + 60);
        release_obj4(a, (char *)o + 72, (char *)o + 76);
        release_box(a, (char *)o + 32);
        fn_27180(a, o->f44);
        fn_27180(a, o->sub.f0);
        call_27180(a, o->f48);
        fn_27180(a, o);
        *p = 0;
    }
    return 0;
}
