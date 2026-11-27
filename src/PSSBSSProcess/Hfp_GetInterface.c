/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_08170c74() __asm__("FUN_08170c74");
int FUN_08171020() __asm__("FUN_08171020");
int FUN_081711d4() __asm__("FUN_081711d4");

void Hfp_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0816f3a4");

void Hfp_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0x8c0;
    ifc->create = FUN_08170c74;
    ifc->destroy = FUN_08171020;
    ifc->ops = FUN_081711d4;
}
