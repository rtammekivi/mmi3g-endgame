/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: fflush=0x080453cc fseeko=0x08045618 ftello=0x080456fc stat=0x08045bf4 */
struct FILE;
extern "C" int fflush(FILE *fp);
extern "C" int fseeko(FILE *fp, long off, int whence);
extern "C" long ftello(FILE *fp);

struct nv_stat {
    unsigned ino;
    unsigned ino_hi;
    long size;
    long size_hi;
    int rest[14];
};
extern "C" int stat(const char *path, nv_stat *st);

struct NvStdFile;
struct NvStdFileVt {
    void *v[5];
    int (*seek)(NvStdFile *f, long long off, int whence);
};

struct NvStdFile {
    NvStdFileVt *vt;
    const char *path;
    int x8[4];
    int mode;
    FILE *fp;
};

int nv_sf_flush(NvStdFile *f) __asm__("FUN_081725e0");
int nv_sf_flush(NvStdFile *f)
{
    if (__builtin_expect(fflush(f->fp) == 0, 1))
        return 0;
    return 0x8000000a;
}

int nv_sf_seek(NvStdFile *f, long long off, int whence) __asm__("FUN_08172620");
int nv_sf_seek(NvStdFile *f, long long off, int whence)
{
    FILE *fp = f->fp;
    int w;
    if (!fp)
        return 0x8000000a;
    switch (whence) {
    case 0:
        w = 0;
        break;
    case 1:
        w = 2;
        break;
    case 2:
        w = 1;
        break;
    default:
        return 0x8000000a;
    }
    if (fseeko(fp, off, w) == 0)
        return 0;
    return 0x8000000a;
}

int nv_sf_tell(NvStdFile *f, long long *pos) __asm__("FUN_081726c0");
int nv_sf_tell(NvStdFile *f, long long *pos)
{
    *pos = 0;
    FILE *fp = f->fp;
    if (!fp)
        return 0x8000000a;
    *pos = ftello(fp);
    return 0;
}

int nv_sf_size(NvStdFile *f, long long *size) __asm__("FUN_08172700");
int nv_sf_size(NvStdFile *f, long long *size)
{
    nv_stat st;
    if (stat(f->path, &st) == -1)
        return 0x8000000a;
    *size = st.size;
    return 0;
}

int nv_sf_set_mode(NvStdFile *f, int mode) __asm__("FUN_08172740");
int nv_sf_set_mode(NvStdFile *f, int mode)
{
    if (f->mode == mode)
        return 0;
    int r = f->vt->seek(f, 0, 2);
    if (r >= 0) {
        f->mode = mode;
        r = 0;
    }
    return r;
}
