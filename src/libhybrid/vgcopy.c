typedef struct VGICopyState {
    char pad[64];
    struct {
        int unk00[2];
        int field08;
        int unk0c[8];
        int field2c;
    } s;
} VGICopyState;

typedef struct VGICopyOwner {
    char pad00[0xbc];
    struct {
        int unk00[4];
        int a;
        int b;
        int c;
        int d;
        int unk20[3];
        int e;
    } blk;
    char pad[0x2d0 - 0xbc - 48];
    VGICopyState *state;
    char pad2[0x2fc - 0x2d4];
    int value;
} VGICopyOwner;

void vgiInitFromState(VGICopyOwner *o)
{
    o->blk.a = o->value;
    o->blk.b = 3;
    o->blk.c = o->state->s.field08;
    o->blk.e = o->state->s.field2c;
    o->blk.d = 0;
}
