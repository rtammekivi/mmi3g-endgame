typedef struct {
    char pad[12];
    void *f12;
    void *f16;
    void *f20;
    void **f24;
} Obj;

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");

int release_obj2(void *a, Obj **p, void **pp)
{
    int i;

    if (pp != 0 && *pp != 0) {
        fn_27180(a, *pp);
        *pp = 0;
    }
    if (p == 0 || *p == 0)
        return 0;
    fn_27180(a, (*p)->f12);
    fn_27180(a, (*p)->f16);
    fn_27180(a, (*p)->f20);
    if ((*p)->f24 != 0) {
        for (i = 0; i < 32; i++)
            fn_27180(a, (*p)->f24[i]);
        fn_27180(a, (*p)->f24);
    }
    fn_27180(a, *p);
    *p = 0;
    return 0;
}
