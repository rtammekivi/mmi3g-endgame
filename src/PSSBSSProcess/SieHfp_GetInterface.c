/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_0818a868() __asm__("FUN_0818a868");
int FUN_0818ad40() __asm__("FUN_0818ad40");
int FUN_0818af50() __asm__("FUN_0818af50");

void SieHfp_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_081881e0");

void SieHfp_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0xcc4;
    ifc->create = FUN_0818a868;
    ifc->destroy = FUN_0818ad40;
    ifc->ops = FUN_0818af50;
}
