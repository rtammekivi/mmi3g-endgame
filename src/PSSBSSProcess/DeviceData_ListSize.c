/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DeviceDataList {
    void *list;
};

int StarRec_LL_size(void *list, int *n) __asm__("FUN_080489bc");
int DeviceData_ListSize(struct DeviceDataList *l, int *n) __asm__("FUN_08090298");

int DeviceData_ListSize(struct DeviceDataList *l, int *n)
{
    int ret = 0;

    if (!l)
        ret = 3;
    else if (!n)
        ret = 3;
    else if (StarRec_LL_size(l->list, n))
        ret = 1;
    return ret;
}
