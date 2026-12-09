extern void vgiPathReset(void *p);

typedef struct VGIPathInit {
    int unk00[7];
    int flags;
    int unk20[1];
    int unk24;
    int unk28[2];
    int unk30;
} VGIPathInit;

void vgiPathInit(VGIPathInit *o, int flags)
{
    o->unk24 = 0;
    o->unk30 = 0;
    o->flags = flags & 0xfff;
    vgiPathReset(o);
}
