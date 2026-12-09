typedef struct {
    char pad[8];
    void *f8;
} Obj;

static int fn_24d64(void *a, Obj *o) __asm__("FUN_00024d64");
static void fn_27180(void *a, void *b) __asm__("FUN_00027180");

int release_obj(void *a, Obj **pp)
{
    int ret = 0;
    Obj *o;

    if (pp != 0 && (o = *pp) != 0) {
        ret = fn_24d64(a, o);
        fn_27180(a, o->f8);
        fn_27180(a, o);
        *pp = 0;
    }
    return ret;
}
