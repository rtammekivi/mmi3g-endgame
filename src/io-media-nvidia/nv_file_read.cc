/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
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

int nv_file_read_buf(NvFile *f, void *buf, unsigned *len) __asm__("FUN_08171340");

int nv_file_read(NvFile *f, long long n, void *buf, long long *got) __asm__("FUN_08171540");
int nv_file_read(NvFile *f, long long n, void *buf, long long *got)
{
    unsigned len = n;
    int r = nv_file_read_buf(f, buf, &len);
    f->pos += len;
    *got = len;
    return r;
}

int nv_file_not_impl(NvFile *f)
{
    return 0x8000000c;
}

void *nv_file_iid(NvFile *f)
{
    return (void *)0x082b6adc;
}
