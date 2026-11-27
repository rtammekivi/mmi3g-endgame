/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_0819b87c() __asm__("FUN_0819b87c");
int FUN_0819bcc0() __asm__("FUN_0819bcc0");
int FUN_0819beac() __asm__("FUN_0819beac");

void Iphone_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_08199750");

void Iphone_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0xb38;
    ifc->create = FUN_0819b87c;
    ifc->destroy = FUN_0819bcc0;
    ifc->ops = FUN_0819beac;
}
