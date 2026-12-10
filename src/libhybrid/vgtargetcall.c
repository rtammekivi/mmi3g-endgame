extern void vgiTargetCall(int ctx, int a, int b, int v, long long c, int w) __asm__("FUN_00045e48");

typedef struct VGITargetOwner {
    char pad00[0x40];
    int unk40[12];
    int value;
    char pad74[0x238 - 0x74];
    int ctx;
} VGITargetOwner;

void vgiForwardTarget(VGITargetOwner *o, int a, int b, int unused, long long c)
{
    vgiTargetCall(o->ctx, a, b, o->value, c, o->value);
}
