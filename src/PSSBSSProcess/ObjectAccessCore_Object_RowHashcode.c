/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Remove(void *a, unsigned int i) __asm__("FUN_08048f6c");
int ObjectAccessCore_Object_SectionCalcOfHashcode(int *hashcode, int context, void *fields) __asm__("FUN_08076188");

int ObjectAccessCore_Object_RowHashcode(int *hashcode, int context, unsigned int cols, void *row)
    __asm__("FUN_0807628c");

int ObjectAccessCore_Object_RowHashcode(int *hashcode, int context, unsigned int cols, void *row)
{
    unsigned int n = 0;

    if (hashcode == 0)
        return 7;
    if (row == 0)
        return 7;
    if (GCFStrArray_GetNumOfItems(row, &n) != 0)
        return 7;
    if (cols != n)
        return 7;
    if (GCFStrArray_Remove(row, 0) != 0)
        return 7;
    if (GCFStrArray_Remove(row, 0) != 0)
        return 7;
    return ObjectAccessCore_Object_SectionCalcOfHashcode(hashcode, context, row);
}
