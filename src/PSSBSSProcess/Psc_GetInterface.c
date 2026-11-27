/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_081874d8() __asm__("FUN_081874d8");
int FUN_08187660() __asm__("FUN_08187660");
int FUN_0818778c() __asm__("FUN_0818778c");

void Psc_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0818073c");

void Psc_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0x1114;
    ifc->create = FUN_081874d8;
    ifc->destroy = FUN_08187660;
    ifc->ops = FUN_0818778c;
}
