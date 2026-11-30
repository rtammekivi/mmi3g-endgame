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
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int DataAccess_AddBuf(const char *name, void *val) __asm__("FUN_0806af30");

int DataAccess_AddBuf(const char *name, void *val)
{
    int ret = 0;
    unsigned int i;

    if (name == 0)
        ret = 2;
    else if (val == 0)
        ret = 2;
    else if (StarRec_PAL_strlen(name) == 0)
        ret = 2;
    else {
        for (i = 0; i < da_buf.count; i++) {
            if (&da_buf.e[i] != 0 && StarRec_PAL_strcmp(da_buf.e[i].name, name) == 0) {
                i = da_buf.count;
                ret = 6;
            }
        }
        if (ret == 0) {
            for (i = 0; i < da_buf.count; i++) {
                if (StarRec_PAL_strlen(da_buf.e[i].name) == 0) {
                    StarRec_PAL_strncpy(da_buf.e[i].name, name, 63);
                    da_buf.e[i].val = val;
                    i = da_buf.count;
                }
            }
        }
    }
    return ret;
}
