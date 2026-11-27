/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_08195a7c() __asm__("FUN_08195a7c");
int FUN_08195eec() __asm__("FUN_08195eec");
int FUN_081960fc() __asm__("FUN_081960fc");

void MotHfp15_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_08192f6c");

void MotHfp15_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0xc08;
    ifc->create = FUN_08195a7c;
    ifc->destroy = FUN_08195eec;
    ifc->ops = FUN_081960fc;
}
