typedef struct {
    char pad[36];
    void *f24;
    void *f28;
} Arg;

extern int fn_1f85c(void *a, void *b, void *c, void *d, void *e, void *f, void *g) __asm__("FUN_0001f85c");

int call_1f85c(void *a, void *b, void *c, void *d, void *e, Arg *f)
{
    return fn_1f85c(f->f28, f->f24, b, c, d, e, a);
}
