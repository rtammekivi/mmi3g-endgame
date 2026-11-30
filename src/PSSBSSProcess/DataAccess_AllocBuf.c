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

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int DataAccess_AllocBuf(unsigned int n) __asm__("FUN_0806aeac");

int DataAccess_AllocBuf(unsigned int n)
{
    int ret = 0;

    if (n == 0)
        ret = 2;
    else if (da_buf.count == 0) {
        if ((da_buf.e = internStarRec_PAL_calloc(n, sizeof(struct DataAccessBufEntry))) == 0)
            ret = 5;
        else
            da_buf.count = n;
    }
    return ret;
}
