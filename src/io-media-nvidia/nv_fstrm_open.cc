/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strcpy=0x08044fb8 strrchr=0x080454f8 strncpy=0x0804575c strcat=0x080455a0 */
extern "C" char *strcpy(char *d, const char *s);
extern "C" char *strrchr(const char *s, int c);
extern "C" char *strncpy(char *d, const char *s, unsigned n);
extern "C" char *strcat(char *d, const char *s);

extern const char s_gp_slash[] __asm__("s_082bc064");

static inline bool nv_failed(int r)
{
    return r < 0;
}

struct gp_file {
    virtual int Open(const char *path, int a, int b, struct gp_stream **s, int c);
};

struct gp_stream {
    virtual void v0();
    virtual int Release();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int Seek(long long pos, int whence);
    virtual void v6();
    virtual int GetSize(unsigned long long *size);
    virtual int SetOrder(int big);
    virtual int Read(unsigned long long size, void *buf, unsigned long long *got);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int ReadU32(unsigned int *v);
};

gp_file *gp_fs_get(void) __asm__("FUN_08170040");
void *gp_malloc(unsigned n) __asm__("FUN_0816fec0");
void *gp_calloc(unsigned n) __asm__("FUN_0816fee0");
void gp_free(void *p) __asm__("FUN_0816ff20");

struct gp_fstrm {
    void *x0;
    unsigned int x4;
    int x8;
    char *x12;
    int x16;
    char pad20[56 - 20];
    char path[512];
    gp_stream *strm;
};

static inline int gp_fstrm_close(gp_fstrm *s)
{
    if (s->strm) {
        s->strm->Release();
        s->strm = 0;
    }
    if (s->x12) {
        gp_free(s->x12);
        s->x12 = 0;
    }
    if (s->x0) {
        gp_free(s->x0);
        s->x0 = 0;
    }
    return 0;
}

int gp_fstrm_open(gp_fstrm *s, const char *path) __asm__("FUN_08217700");
int gp_fstrm_open(gp_fstrm *s, const char *path)
{
    unsigned long pos[8];
    unsigned long size[8];
    unsigned long long end;
    unsigned int len;
    unsigned int type;
    unsigned long long got;
    unsigned int n, total, off, i, next;
    char *dst;
    const char *p;
    int k;
    int err = 0;
    if (s->x0)
        gp_fstrm_close(s);
    s->x16 = 0;
    s->strm = 0;
    if (nv_failed(gp_fs_get()->Open(path, 0, 0, &s->strm, 0))) {
        err = -1;
        goto done;
    }
    strcpy(s->path, path);
    if (nv_failed(s->strm->SetOrder(0))) {
        err = -4;
        goto done;
    }
    if (nv_failed(s->strm->GetSize(&end))) {
        err = -4;
        goto done;
    }
    s->x4 = end;
    n = 0;
    total = 0;
    for (off = 0; off < s->x4; off += len) {
        if (nv_failed(s->strm->Seek(off, 0))) {
            err = -4;
            goto done;
        }
        if (nv_failed(s->strm->ReadU32(&len))) {
            err = -4;
            goto done;
        }
        if (len == 0) {
            len = s->x4 - off;
            if (len == 0)
                break;
        }
        if (nv_failed(s->strm->ReadU32(&type))) {
            err = -4;
            goto done;
        }
        if (type == 0x6d646174) {
            if (off + len > s->x4)
                len = s->x4 - off;
            pos[n] = off;
            size[n] = len;
            n++;
            total += len;
            if (n == 8)
                break;
        }
    }
    if (nv_failed(s->strm->Seek(0, 0))) {
        err = -4;
        goto done;
    }
    if (nv_failed(s->strm->SetOrder(1))) {
        err = -4;
        goto done;
    }
    s->x0 = gp_malloc(s->x4 - total);
    if (s->x0 == 0) {
        err = -3;
        goto done;
    }
    off = 0;
    i = 0;
    dst = (char *)s->x0;
    while (off < s->x4) {
        if (off == pos[i]) {
            off += size[i];
            i++;
        } else {
            if (nv_failed(s->strm->Seek(off, 0))) {
                err = -4;
                goto done;
            }
            next = i < n ? pos[i] : s->x4;
            if (nv_failed(s->strm->Read(next - off, dst, &got))) {
                err = -4;
                goto done;
            }
            dst += got;
            off += got;
        }
    }
    p = strrchr(path, '\\');
    if (p == 0)
        p = strrchr(path, '/');
    if (p) {
        k = p - path;
        s->x12 = (char *)gp_calloc(k + 2);
        if (s->x12 == 0) {
            err = -3;
            goto done;
        }
        strncpy(s->x12, path, k);
        strcat(s->x12, s_gp_slash);
    }
    s->x4 -= total;
done:
    return err;
}
