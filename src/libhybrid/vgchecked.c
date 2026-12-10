extern int hgObjMarked(void *o);

typedef struct VGIChecked {
    char pad0[36];
    int type;
    char pad28[0x238 - 40];
    void *marked;
} VGIChecked;

int vgiChecked(VGIChecked *o, int n)
{
    if (hgObjMarked(o->marked) != 0)
        return 0;
    if (n != 0)
        return n > 0;
    if (o->type == 0x1700)
        return 0;
    return *(int *)((char *)o + 0x1bc) & 1;
}
