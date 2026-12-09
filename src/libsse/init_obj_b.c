extern void fn_2a44c(void *o, float v) __asm__("FUN_0002a44c");

typedef struct {
    char pad0[16];
    int f16;
    int f20;
    char pad1[28 - 24];
    float f28;
    char pad2[60 - 32];
    float f60;
    float f64;
    char pad3[76 - 68];
    float f76;
    float f80;
} Obj;

int init_obj_b(Obj *o)
{
    int ret = 0;

    if (o == 0)
        ret = 0x102;
    else {
        o->f16 = 1;
        o->f80 = 0.0f;
        o->f76 = 0.0f;
        o->f28 = 1.0f;
        o->f20 = ret;
        o->f60 = o->f64;
        fn_2a44c(o, 25.0f);
    }
    return ret;
}
