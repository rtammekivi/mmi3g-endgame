/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct PdbLayout {
    short sizes[16];
    int count;
    int size;
};

int PdbLayout_Init(struct PdbLayout *layout) __asm__("FUN_080a4a30");

int PdbLayout_Init(struct PdbLayout *layout)
{
    int i;

    if (layout == 0)
        return 1;
    for (i = 0; i < 16; i++)
        layout->sizes[i] = 0;
    layout->count = 0;
    layout->size = 8;
    return 0;
}
