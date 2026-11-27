/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_0819e78c() __asm__("FUN_0819e78c");
int FUN_0819ec08() __asm__("FUN_0819ec08");
int FUN_0819ee18() __asm__("FUN_0819ee18");

void AppleIphone_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0819c224");

void AppleIphone_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0xbf8;
    ifc->create = FUN_0819e78c;
    ifc->destroy = FUN_0819ec08;
    ifc->ops = FUN_0819ee18;
}
