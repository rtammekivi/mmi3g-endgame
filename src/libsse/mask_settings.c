typedef struct {
    char pad0[14];
    unsigned short h14;
    char pad16[4];
    unsigned short h20;
    char pad22[62];
    int f84;
    char pad88[16];
    int f104;
    char pad108[12];
    long f120;
    char pad124[12];
    long f136, f140;
    char pad144[78];
    unsigned short h222, h224, h226;
} In;

typedef struct {
    int f0, f4, f8, f12, f16, f20;
    int f24;
    int f28;
    int f32, f36;
    float f40[4];
    const float *f56;
    int f60;
    float f64;
    int f68, f72;
    float f76, f80, f84;
    short h88;
    float f92, f96, f100;
    short h104;
    int f108;
    int f112;
    float f116, f120;
    int f124;
    float f128, f132, f136, f140, f144;
    int f148;
} Obj;

static const float weights[129] = { 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.247f, 0.242f, 0.237f, 0.233f, 0.228f, 0.224f, 0.219f, 0.215f, 0.211f, 0.208f, 0.204f, 0.201f, 0.197f, 0.194f, 0.191f, 0.188f, 0.185f, 0.183f, 0.18f, 0.177f, 0.175f, 0.173f, 0.17f, 0.168f, 0.166f, 0.164f, 0.162f, 0.16f, 0.158f, 0.157f, 0.155f, 0.153f, 0.152f, 0.15f, 0.149f, 0.148f, 0.146f, 0.145f, 0.144f, 0.143f, 0.141f, 0.14f, 0.139f, 0.138f, 0.137f, 0.136f, 0.136f, 0.135f, 0.134f, 0.133f, 0.132f, 0.132f, 0.131f, 0.13f, 0.13f, 0.129f, };
int mask_settings(const In *a, Obj *o, int k)
{
    int ret = 0;

    if (a == 0 || o == 0)
        ret = 0x101;
    else {
        float slow;
        int order;

        o->f0 = a->h222;
        o->f8 = a->h226;
        o->f12 = a->h224;
        o->f4 = a->h20;
        o->f16 = a->h14;
        o->f32 = a->f140;
        o->f36 = a->f136;
        o->f24 = a->f120;
        o->f28 = 1;
        o->f108 = 3;
        o->f112 = 25;
        o->f116 = 300.0f;
        slow = 5.0f;
        o->f120 = 4.0f;
        o->f124 = 500;
        o->f128 = slow;
        o->f132 = slow;
        o->f136 = 2.5f;
        o->f140 = 1.2f;
        o->f144 = 1.2f;
        order = 10;
        o->f148 = order;
        if (k == 0) {
            o->f20 = a->f84;
            o->f40[0] = -44.3f;
            if (o->f16 > 1)
                o->f40[1] = 0.0f;
            if (o->f16 > 2)
                o->f40[2] = 0.0f;
            if (o->f16 > 3)
                o->f40[3] = 0.0f;
            o->f64 = 10.0f;
            o->f68 = 19;
            o->f72 = 103;
        } else {
            o->f20 = a->f104;
            o->f40[0] = 124.4f;
            if (o->f16 > 1)
                o->f40[1] = 0.0f;
            if (o->f16 > 2)
                o->f40[2] = 0.0f;
            if (o->f16 > 3)
                o->f40[3] = 0.0f;
            o->f64 = 10.0f;
            o->f68 = 19;
            o->f72 = 72;
        }
        o->f76 = 0.01f;
        o->f80 = 0.1f;
        o->f84 = 1.5f;
        o->h88 = order;
        o->f92 = 2.0f;
        o->f96 = slow;
        o->f100 = 1.5f;
        o->h104 = 200;
        if (o->f20 == 1) {
            o->f56 = 0;
            o->f60 = 0;
        } else {
            o->f56 = weights;
            o->f60 = 129;
        }
    }
    return ret;
}
