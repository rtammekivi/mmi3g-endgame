/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct PdbLayout {
    unsigned short sizes[16];
    int count;
    int size;
};

int PdbLayout_AddEntry(struct PdbLayout *layout, unsigned short type, unsigned short count) __asm__("FUN_080a4a5c");

int PdbLayout_AddEntry(struct PdbLayout *layout, unsigned short type, unsigned short count)
{
    int ret;

    if (layout == 0) {
        ret = 1;
    } else if (type > 15 || layout->sizes[type] != 0 || (type == 1 && count == 0) || (type == 2 && count != 1) ||
               (type == 3 && count != 1) || (type == 4 && count != 1) || (type == 5 && count != 1)) {
        ret = 3;
    } else {
        layout->sizes[type] = count;
        layout->count++;
        layout->size += 4;
        if (type == 1 || type == 3)
            layout->size += count * 2;
        else if (type == 2)
            layout->size += count * 4;
        else if (type == 4 || type == 5)
            layout->size += count * 4;
        ret = 0;
    }
    return ret;
}
