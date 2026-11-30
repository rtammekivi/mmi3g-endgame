/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int TelType_fromStr(const char *s, int *out) __asm__("FUN_08089dbc");

int DeviceData_TelTypeList_fromStr(void *list, int *out, int noDefault) __asm__("FUN_08089df0");

int DeviceData_TelTypeList_fromStr(void *list, int *out, int noDefault)
{
    int ret = 0;
    unsigned int n = 0;
    unsigned int i;
    char *s = 0;
    int v = 0;

    if (list == 0)
        ret = 1;
    else if (out == 0)
        ret = 1;
    else if (GCFStrArray_GetNumOfItems(list, &n) != 0)
        ret = 1;
    else {
        *out = 0;
        for (i = 0; i < n; i++) {
            if (GCFStrArray_Get(list, i, &s) != 0 || TelType_fromStr(s, &v) == 1) {
                i = n;
                ret = 1;
            } else
                *out |= v;
        }
        if (noDefault == 0) {
            if (ret == 0 && *out == 0)
                *out = 8;
        }
    }
    return ret;
}
