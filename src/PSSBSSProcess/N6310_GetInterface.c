/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_08177e50() __asm__("FUN_08177e50");
int FUN_0817823c() __asm__("FUN_0817823c");
int FUN_08178410() __asm__("FUN_08178410");

void N6310_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_081764fc");

void N6310_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0x934;
    ifc->create = FUN_08177e50;
    ifc->destroy = FUN_0817823c;
    ifc->ops = FUN_08178410;
}
