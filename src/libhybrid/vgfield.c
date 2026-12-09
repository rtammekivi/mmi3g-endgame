typedef struct VGIHolder {
    char pad[0x2fc];
    int value;
} VGIHolder;

void vgiSetValue(VGIHolder *h, int v)
{
    h->value = v;
}
