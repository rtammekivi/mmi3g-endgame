/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccessBufEntry {
    char name[64];
    void *val;
};

struct DataAccessBuf {
    unsigned int count;
    struct DataAccessBufEntry *e;
};

extern struct DataAccessBuf da_buf __asm__("d_0839ee9c");

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int DataAccess_GetBuf(const char *name, void **val) __asm__("FUN_0806b070");

int DataAccess_GetBuf(const char *name, void **val)
{
    int ret = 7;
    unsigned int i = 0;

    if (name == 0)
        ret = 2;
    else if (val == 0)
        ret = 2;
    else {
        for (; i < da_buf.count; i++) {
            if (&da_buf.e[i] != 0 && StarRec_PAL_strcmp(da_buf.e[i].name, name) == 0) {
                ret = 0;
                *val = da_buf.e[i].val;
                i = da_buf.count;
            }
        }
    }
    return ret;
}
