typedef struct VGIVec3 {
    int a;
    int b;
    int c;
} VGIVec3;

extern int vgiFloatToFixed(float v, int frac);

VGIVec3 vgiVec3Make(float x)
{
    VGIVec3 r;
    union {
        float f;
        unsigned i;
    } u;
    float y, z;
    int e;

    y = x + x;
    y = y * y;
    z = y * 0.4444444477558136f;
    u.f = y;
    e = 141 - ((u.i >> 23) & 0xff);
    r.a = vgiFloatToFixed(y, e);
    r.b = vgiFloatToFixed(z, e);
    r.c = -e - 15;
    return r;
}
