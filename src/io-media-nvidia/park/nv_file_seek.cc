/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: lseek64=0x08045d2c */
extern "C" long long lseek64(int fd, long long off, int whence);

struct NvFileBuf {
    unsigned count;
    unsigned off;
    char *buf;
    int eof;
};

struct NvFile {
    void *vptr;
    int x4[5];
    int fd;
    NvFileBuf b;
    long long pos;
    long long size;
};

int nv_file_buf_reset(NvFileBuf *b) __asm__("FUN_081716c0");

int nv_file_seek(NvFile *f, long long off, int whence) __asm__("FUN_081711a0");
int nv_file_seek(NvFile *f, long long off, int whence)
{
    if (__builtin_expect(f->fd == -1, 1))
        return 0x8000000a;
    long long old = f->pos;
    switch (whence) {
    case 0:
        f->pos = off;
        break;
    case 1:
        f->pos = f->size + off;
        break;
    default:
        f->pos = old + off;
        break;
    }
    int d = (int)(f->pos - old);
    unsigned ad = d < 0 ? -d : d;
    if (!(__builtin_expect(old > f->pos, 0))) {
        if (ad < f->b.count) {
            f->b.count -= ad;
            f->b.off += ad;
            return 0;
        }
    } else {
        if (f->b.off >= ad) {
            f->b.off -= ad;
            f->b.count += ad;
            return 0;
        }
    }
    nv_file_buf_reset(&f->b);
    if (lseek64(f->fd, f->pos, 0) == -1)
        return 0x8000001d;
    return 0;
}

int nv_file_get_pos(NvFile *f, long long *p)
{
    *p = 0;
    if (f->fd == -1)
        return 0x8000000a;
    *p = f->pos;
    return 0;
}

int nv_file_get_size(NvFile *f, long long *p)
{
    *p = 0;
    if (f->fd == -1)
        return 0x8000000a;
    *p = f->size;
    return 0;
}
