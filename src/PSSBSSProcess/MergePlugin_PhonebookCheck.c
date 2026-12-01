/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int MtagPlugin_SelectInt(const char *table, const char *column, void *names, void *values, void *types,
                         int *out) __asm__("FUN_080a6708");

extern const char s_mtagPhonebooks[] __asm__("s_082c6754");
extern const char s_id[] __asm__("s_082c6818");
extern const char s_numeric[] __asm__("s_082c6c8c");

int MergePlugin_PhonebookCheck(int pbId) __asm__("FUN_080a818c");

int MergePlugin_PhonebookCheck(int pbId0)
{
    register int pbId __asm__("r9") = pbId0;
    register int busy __asm__("r10");
    void *names = 0;
    void *values = 0;
    void *types = 0;
    int id = 0;
    int ret = 0;

    __asm__ ("" : "=r" (busy));
    if (GCFStrArray_Init(&names) == 0 && GCFStrArray_Init(&values) == 0 && GCFStrArray_Init(&types) == 0) {
        __asm__ ("" : : "r" (busy));
        {
            register const char *idStr __asm__("r10") = s_id;
            if (GCFStrArray_Add(names, idStr) == 0 && GCFStrArray_AddByInteger(values, pbId) == 0
                && GCFStrArray_Add(types, s_numeric) == 0)
            {
                ret = 1;
                if (MtagPlugin_SelectInt(s_mtagPhonebooks, idStr, names, values, types, &id) == 0)
                    ret = 0;
            }
        }
    }
    if (names != 0 && GCFStrArray_DeInit(&names) != 0)
        ret = 0;
    if (values != 0 && GCFStrArray_DeInit(&values) != 0)
        ret = 0;
    if (types != 0 && GCFStrArray_DeInit(&types) != 0)
        ret = 0;
    return ret;
}
