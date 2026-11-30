/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct FsFileW {
    void *vt;
    int pad[6];
    unsigned char *cur;
};

unsigned fs_file_word(FsFileW *f) __asm__("FUN_08182e60");
unsigned fs_file_word(FsFileW *f)
{
    unsigned char *p = f->cur;
    return p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
}
