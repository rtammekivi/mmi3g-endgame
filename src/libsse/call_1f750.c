typedef struct {
    char pad[36];
    void *f24;
} Arg;

extern int read_types(void *a, void *b, void *c, void *d, void *e);

int call_1f750(void *a, void *b, void *c, void *d, Arg *e)
{
    return read_types(e->f24, b, c, d, a);
}
