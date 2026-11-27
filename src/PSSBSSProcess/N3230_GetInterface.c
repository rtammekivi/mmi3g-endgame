/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_08175b58() __asm__("FUN_08175b58");
int FUN_08175f9c() __asm__("FUN_08175f9c");
int FUN_08176184() __asm__("FUN_08176184");

void N3230_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0817404c");

void N3230_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0xb24;
    ifc->create = FUN_08175b58;
    ifc->destroy = FUN_08175f9c;
    ifc->ops = FUN_08176184;
}
