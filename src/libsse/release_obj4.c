typedef struct {
    char pad[64];
    struct {
        char pad[28];
        void **f28;
    } sub;
} Obj;

extern void fn_27180(void *a, void *b) __asm__("FUN_00027180");

int release_obj4(void *a, Obj **p, void **q)
{
    int i;

    if (p != 0 && *p != 0) {
        if ((*p)->sub.f28 != 0) {
            for (i = 0; i < 32; i++)
                fn_27180(a, (*p)->sub.f28[i]);
            fn_27180(a, (*p)->sub.f28);
        }
        fn_27180(a, *p);
        *p = 0;
    }
    if (q != 0 && *q != 0) {
        fn_27180(a, *q);
        *q = 0;
    }
    return 0;
}
