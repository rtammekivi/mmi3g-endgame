/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_081a0d58() __asm__("FUN_081a0d58");
int FUN_081a1018() __asm__("FUN_081a1018");
int FUN_081a11bc() __asm__("FUN_081a11bc");

void Ecall_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0819f194");

void Ecall_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0x968;
    ifc->create = FUN_081a0d58;
    ifc->destroy = FUN_081a1018;
    ifc->ops = FUN_081a11bc;
}
