typedef struct {
    char pad[540];
    int f;
} Obj;

int field_ptr_21c(Obj *o, void **out)
{
    int ret = 0;

    if (out == 0)
        ret = 0x101;
    else if (o != 0)
        *out = &o->f;
    else
        ret = 0x102;
    return ret;
}
