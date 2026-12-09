typedef struct {
    char pad0[20];
    float f20;
    float f24;
    char pad1[64 - 28];
    float f64;
    char pad2[76 - 68];
    float f76;
    char pad3[96 - 80];
    int f96;
    int f100;
    int f104;
    int f108;
    char pad4[116 - 112];
    float f116;
    float f120;
    float f124;
    float f128;
} Obj;

int reset_limits(Obj *o)
{
    int ret = 0;

    if (o == 0)
        ret = 0x102;
    else {
        o->f20 = 0.0f;
        o->f24 = 0.0f;
        o->f96 = ret;
        o->f100 = ret;
        o->f108 = ret;
        o->f104 = ret;
        o->f116 = o->f64;
        o->f120 = o->f76;
        o->f124 = o->f64;
        o->f128 = o->f76;
    }
    return ret;
}
