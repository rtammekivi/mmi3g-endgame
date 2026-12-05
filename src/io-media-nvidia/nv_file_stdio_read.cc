/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -finline-functions -fno-strict-aliasing */
static inline bool NV_FAILED(int r) { return r < 0; }
/* asmtree-syms: fread=0x08045894 fwrite=0x08045c0c ferror=0x080456c0 */
struct FILE;
extern "C" unsigned fread(void *p, unsigned sz, unsigned n, FILE *fp);
extern "C" unsigned fwrite(const void *p, unsigned sz, unsigned n, FILE *fp);
extern "C" int ferror(FILE *fp);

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

static inline int nv_sf_set_mode(NvStdFile *f, int mode)
{
    if (f->mode == mode)
        return 0;
    int r = f->vt->seek(f, 0, 2);
    if (NV_FAILED(r))
        return r;
    f->mode = mode;
    return 0;
}

int nv_sf_read(NvStdFile *f, long long n, char *buf, long long *got) __asm__("FUN_08172780");
int nv_sf_read(NvStdFile *f, long long n, char *buf, long long *const got)
{
    int r = nv_sf_set_mode(f, 1);
    if (NV_FAILED(r))
        return r;
    *got = 0;
    const long long max = 0x1000;
    while (n != 0) {
        unsigned chunk = n > max ? max : n;
        unsigned len = fread(buf, 1, chunk, f->fp);
        n -= len;
        *got += len;
        buf += len;
        if (len != chunk)
            return ferror(f->fp) ? 0x8000001d : 0x8000001c;
    }
    return 0;
}

int nv_sf_write(NvStdFile *f, long long n, const char *buf, long long *written) __asm__("FUN_08172880");
int nv_sf_write(NvStdFile *f, long long n, const char *buf, long long *written)
{
    int r = nv_sf_set_mode(f, 0);
    if (NV_FAILED(r))
        return r;
    unsigned len = fwrite(buf, 1, n, f->fp);
    *written = len;
    if (len == n)
        return 0;
    if (ferror(f->fp))
        return 0x8000001e;
    return 0x8000000a;
}

const char *nv_sf_eol(NvStdFile *f)
{
    return (const char *)0x082b6fd8;
}
