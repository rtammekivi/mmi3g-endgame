typedef struct {
    char pad[400];
    void **f400;
} Slots;

static void fn_27180(void *a, void *b) __asm__("FUN_00027180");

int release_slots(void *a, Slots **pp, void **rr)
{
    int i;

    if (rr != 0 && *rr != 0) {
        fn_27180(a, *rr);
        *rr = 0;
    }
    if (pp != 0 && *pp != 0) {
        if ((*pp)->f400 != 0) {
            for (i = 0; i < 32; i++)
                fn_27180(a, (*pp)->f400[i]);
            fn_27180(a, (*pp)->f400);
        }
        fn_27180(a, *pp);
        *pp = 0;
    }
    return 0;
}
