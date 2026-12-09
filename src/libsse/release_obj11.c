typedef struct {
    char pad[56];
    void *f56;
    void *f60;
    struct {
        void *f0;
        char pad[8 - 4];
        void *f8;
        void *f12;
        void *f16;
    } sub;
} Obj;

typedef struct {
    char pad[4];
    void *f4;
} Aux;

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");
extern void call_27180(void *a, void *b);
extern int release_box3(void *a, void *pp);

int release_obj11(void *a, Obj **p, Aux **q)
{
    Obj *o;

    if (q != 0 && *q != 0) {
        fn_27180(a, (void *)**(int **)q);
        fn_27180(a, (*q)->f4);
        fn_27180(a, *q);
        *q = 0;
    }
    if (p != 0 && (o = *p) != 0) {
        release_box3(a, (char *)o + 156);
        release_box3(a, (char *)o + 200);
        fn_27180(a, o->f60);
        fn_27180(a, o->f56);
        fn_27180(a, o->sub.f0);
        fn_27180(a, o->sub.f12);
        fn_27180(a, o->sub.f16);
        call_27180(a, o->sub.f8);
        fn_27180(a, o);
        *p = 0;
    }
    return 0;
}
