typedef struct Obj {
    int f0, f4, f8, f12, f16, f20, f24, f28, f32, f36, f40;
} Obj;

int field_value(Obj *o, int type, void *out)
{
    int rc = 0;
    int v;

    *(int *)out = 0;
    if (type >= 1 && type <= 12) {
        if (type == 2) {
            v = o->f12;
        } else if (type == 3) {
            v = o->f16;
        } else if (type == 4) {
            v = o->f20;
        } else if (type == 1) {
            v = o->f8;
        } else if (type == 9) {
            v = o->f32;
        } else if (type == 10) {
            if (o->f32 != 1)
                goto bad;
            *(short *)out = *(short *)((char *)o + 36);
            goto done;
        } else if (type == 11) {
            if (o->f32 != 2)
                goto bad;
            *(short *)out = *(short *)((char *)o + 38);
            goto done;
        } else if (type == 12) {
            v = o->f40;
        } else {
        bad:
            rc = 0x18005;
            goto done;
        }
    } else {
        rc = 0x18004;
        v = 0;
    }
    *(int *)out = v;
done:
    return rc;
}
