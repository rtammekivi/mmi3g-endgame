/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_0817fca4() __asm__("FUN_0817fca4");
int FUN_08180198() __asm__("FUN_08180198");
int FUN_081803c4() __asm__("FUN_081803c4");

void GsmSia_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0817d2cc");

void GsmSia_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0xcd0;
    ifc->create = FUN_0817fca4;
    ifc->destroy = FUN_08180198;
    ifc->ops = FUN_081803c4;
}
