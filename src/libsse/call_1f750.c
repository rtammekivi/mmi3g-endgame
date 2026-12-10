typedef struct {
    char pad[36];
    void *f24;
} Arg;

extern int fn_1f750(void *a, void *b, void *c, void *d, void *e) __asm__("FUN_0001f750");

int call_1f750(void *a, void *b, void *c, void *d, Arg *e)
{
    return fn_1f750(e->f24, b, c, d, a);
}
