/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_0818d580() __asm__("FUN_0818d580");
int FUN_0818da24() __asm__("FUN_0818da24");
int FUN_0818dbfc() __asm__("FUN_0818dbfc");

void Hfp15_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0818b3d8");

void Hfp15_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0xd34;
    ifc->create = FUN_0818d580;
    ifc->destroy = FUN_0818da24;
    ifc->ops = FUN_0818dbfc;
}
