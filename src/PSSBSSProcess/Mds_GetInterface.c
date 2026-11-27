/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_0817c368() __asm__("FUN_0817c368");
int FUN_0817c7bc() __asm__("FUN_0817c7bc");
int FUN_0817ca1c() __asm__("FUN_0817ca1c");

void Mds_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_08178788");

void Mds_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0x1110;
    ifc->create = FUN_0817c368;
    ifc->destroy = FUN_0817c7bc;
    ifc->ops = FUN_0817ca1c;
}
