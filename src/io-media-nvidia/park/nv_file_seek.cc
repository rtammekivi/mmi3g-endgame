/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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
struct NvFileM : NvFile {
    int seek(long long off, int whence) __asm__("FUN_081711a0");
};

int NvFileM::seek(long long off, int whence)
{
    if (fd == -1)
        return 0x8000000a;
    long long old = pos;
    switch (whence) {
    case 0:
        pos = off;
        break;
    case 1:
        pos = size + off;
        break;
    default:
        pos = old + off;
        break;
    }
    int d = pos - old;
    unsigned ad = d < 0 ? -d : d;
    if (old <= pos) {
        if (ad < b.count) {
            b.count -= ad;
            b.off += ad;
            return 0;
        }
    } else if (b.off >= ad) {
        b.off -= ad;
        b.count += ad;
        return 0;
    }
    nv_file_buf_reset(&b);
    if (lseek64(fd, pos, 0) == -1)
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
