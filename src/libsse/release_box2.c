typedef struct {
    void *f0;
} Box;

static void fn_27180(void *a, void *b) __asm__("FUN_00027180");

int release_box2(void *a, Box **pp)
{
    if (pp != 0 && *pp != 0) {
        fn_27180(a, (*pp)->f0);
        fn_27180(a, *pp);
        *pp = 0;
    }
    return 0;
}
