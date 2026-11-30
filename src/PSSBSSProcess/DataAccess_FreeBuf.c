/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct DataAccessBuf {
    int len;
    void *data;
};

extern struct DataAccessBuf da_buf __asm__("d_0839ee9c");

void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int DataAccess_FreeBuf(void) __asm__("FUN_0806aef8");

int DataAccess_FreeBuf(void)
{
    int ret = 0;

    if (!da_buf.data)
        ret = 1;
    else {
        internStarRec_PAL_free(da_buf.data);
        da_buf.data = 0;
        da_buf.len = 0;
    }
    return ret;
}
