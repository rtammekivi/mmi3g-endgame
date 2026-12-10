typedef struct VGIHeapObj {
    int unk00;
    void *pool;
    char pad[0x118 - 8];
    void (*callback)(void *pool);
} VGIHeapObj;

void vgiUnk40ec4(VGIHeapObj *h)
{
    h->callback(h->pool);
}
