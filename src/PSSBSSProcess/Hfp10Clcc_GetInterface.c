/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_08198d1c() __asm__("FUN_08198d1c");
int FUN_081991c0() __asm__("FUN_081991c0");
int FUN_081993cc() __asm__("FUN_081993cc");

void Hfp10Clcc_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0819647c");

void Hfp10Clcc_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0xbf8;
    ifc->create = FUN_08198d1c;
    ifc->destroy = FUN_081991c0;
    ifc->ops = FUN_081993cc;
}
