/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_0816e364() __asm__("FUN_0816e364");
int FUN_0816e8ec() __asm__("FUN_0816e8ec");
int FUN_0816ec04() __asm__("FUN_0816ec04");

void AC75_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0816807c");

void AC75_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0x1bb4;
    ifc->create = FUN_0816e364;
    ifc->destroy = FUN_0816e8ec;
    ifc->ops = FUN_0816ec04;
}
