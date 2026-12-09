typedef struct {
    char pad[24];
    void *f24;
    char pad2[36 - 28];
    void *f36;
    char pad3[44 - 40];
    void *f44;
    char pad4[64 - 48];
    struct {
        char pad[16];
        void **f16;
    } sub;
} Obj;

typedef struct {
    void *f0;
} Aux;

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");
extern void call_27180(void *a, void *b);
extern int release_box(void *a, void *pp);

int release_obj10(void *a, Obj **p, Aux **q)
{
    int i;

    if (q != 0 && *q != 0) {
        fn_27180(a, (*q)->f0);
        fn_27180(a, *q);
        *q = 0;
    }
    if (p == 0 || *p == 0)
        return 0;
    if ((*p)->sub.f16 != 0) {
        for (i = 0; i < 32; i++)
            fn_27180(a, (*p)->sub.f16[i]);
        fn_27180(a, (*p)->sub.f16);
    }
    release_box(a, &(*p)->f36);
    fn_27180(a, (*p)->f24);
    call_27180(a, (*p)->f44);
    fn_27180(a, *p);
    *p = 0;
    return 0;
}
