/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneDrvIf {
    unsigned int size;
    void *create;
    void *destroy;
    void *ops;
};

int FUN_0818fd8c() __asm__("FUN_0818fd8c");
int FUN_081901b0() __asm__("FUN_081901b0");
int FUN_08190394() __asm__("FUN_08190394");

void MotV3Hfp_GetInterface(struct GPhoneDrvIf *ifc) __asm__("FUN_0818dfe0");

void MotV3Hfp_GetInterface(struct GPhoneDrvIf *ifc)
{
    ifc->size = 0x9b0;
    ifc->create = FUN_0818fd8c;
    ifc->destroy = FUN_081901b0;
    ifc->ops = FUN_08190394;
}
