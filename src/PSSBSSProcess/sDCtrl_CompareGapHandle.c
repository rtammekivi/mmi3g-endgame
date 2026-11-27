/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl_comp {
    int type;
    char name[0x40];
    int gapHandle;
    char pad48[4];
    char address[0x14];
};

int sDCtrl_CompareGapHandle(struct DCtrl_comp *comp, int *pHandle) __asm__("FUN_080b5b40");

int sDCtrl_CompareGapHandle(struct DCtrl_comp *comp, int *pHandle)
{
    if (comp == 0)
        return -1;
    if (comp->type != 1)
        return -1;
    return comp->gapHandle != *pHandle;
}
