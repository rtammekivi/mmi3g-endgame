/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DCtrl_comp {
    int type;
    char name[0x40];
    int gapHandle;
    char pad48[4];
    char address[0x14];
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int sDCtrl_CompareVCardAddress(struct DCtrl_comp *comp, const char *address) __asm__("FUN_080b5c70");

int sDCtrl_CompareVCardAddress(struct DCtrl_comp *comp, const char *address)
{
    int ret;

    if (comp == 0)
        ret = -1;
    else if (address == 0)
        ret = -1;
    else if (comp->type != 1)
        ret = -1;
    else
        ret = StarRec_PAL_strcmp(comp->address, address);
    return ret;
}
