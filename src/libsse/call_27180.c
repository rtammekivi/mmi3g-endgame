typedef struct {
    char pad[12];
    int f0c;
} Obj;

extern void pool_free(Obj *o, void *b);

void call_27180(Obj *o, void *b)
{
    if (o != 0 && o->f0c == 0)
        pool_free(o, b);
}
