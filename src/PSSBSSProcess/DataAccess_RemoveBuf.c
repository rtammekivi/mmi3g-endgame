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
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int DataAccess_RemoveBuf(const char *name) __asm__("FUN_0806affc");

int DataAccess_RemoveBuf(const char *name)
{
    int ret = 7;
    unsigned int i;

    if (name == 0)
        ret = 2;
    else {
        for (i = 0; i < da_buf.count; i++) {
            if (&da_buf.e[i] != 0 && StarRec_PAL_strcmp(da_buf.e[i].name, name) == 0) {
                StarRec_PAL_memset(&da_buf.e[i], 0, sizeof(struct DataAccessBufEntry));
                ret = 0;
                i = da_buf.count;
            }
        }
    }
    return ret;
}
