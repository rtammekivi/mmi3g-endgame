#include <string.h>

typedef struct VGIBlock {
    int w[8];
} VGIBlock;

typedef struct VGIOwner {
    char pad[0x60c];
    VGIBlock block;
} VGIOwner;

void vgiClearBlock(VGIOwner *o)
{
    memset(&o->block, 0, sizeof o->block);
}
