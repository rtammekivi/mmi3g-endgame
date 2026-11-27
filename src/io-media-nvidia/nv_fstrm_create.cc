/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: strncmp=0x0804572c */
extern "C" int strncmp(const char *a, const char *b, unsigned n);

extern const char s_gp_file1[] __asm__("s_082bc054");
extern const char s_gp_file2[] __asm__("s_082bc05c");

struct gp_file {
    virtual int Open(const char *path, int a, int b, struct gp_stream **s, int c);
};

struct gp_stream {
    virtual void v0();
    virtual int Release();
};

gp_file *gp_fs_get(void) __asm__("FUN_08170040");
void *gp_calloc(unsigned n) __asm__("FUN_0816fee0");
void gp_free(void *p) __asm__("FUN_0816ff20");

struct gp_fstrm {
    void *x0;
    int x4;
    int x8;
    void *x12;
    char pad16[32 - 16];
    int (*open)(gp_fstrm *s, const char *path);
    int (*close)(gp_fstrm *s);
    int (*release)(gp_fstrm *s);
    void *x44;
    int (*seek)(gp_fstrm *s, int pos);
    long long (*read)(gp_fstrm *s, void *buf, unsigned long long size, unsigned long long n);
    char pad56[0x238 - 56];
    gp_stream *strm;
};

int gp_fstrm_open(gp_fstrm *s, const char *path) __asm__("FUN_08217700");
int gp_fstrm_close(gp_fstrm *s) __asm__("FUN_08217be0");
int gp_fstrm_release(gp_fstrm *s) __asm__("FUN_08217660");
int gp_fstrm_seek(gp_fstrm *s, int pos) __asm__("FUN_08217b00");
long long gp_fstrm_read(gp_fstrm *s, void *buf, unsigned long long size, unsigned long long n) __asm__("FUN_08217b60");

int gp_fstrm_create(const char *path, gp_fstrm **out) __asm__("FUN_08217460");
int gp_fstrm_create(const char *path, gp_fstrm **out)
{
    int err = -3;
    gp_fstrm *s = (gp_fstrm *)gp_calloc(0x23c);
    if (s) {
        s->release = gp_fstrm_release;
        s->open = gp_fstrm_open;
        s->close = gp_fstrm_close;
        s->seek = gp_fstrm_seek;
        s->read = gp_fstrm_read;
        err = s->open(s, path);
        if (err == 0) {
            *out = s;
        } else {
            if (s->x0) {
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
            }
            gp_free(s);
        }
    }
    return err;
}

int gp_fstrm_open_url(const char *url, gp_fstrm **out) __asm__("FUN_08217580");
int gp_fstrm_open_url(const char *url, gp_fstrm **out)
{
    if (strncmp(url, s_gp_file1, 7) != 0 && strncmp(url, s_gp_file2, 7) != 0)
        return gp_fstrm_create(url, out);
    return gp_fstrm_create(url + 7, out);
}

int gp_fstrm_probe(const char *path) __asm__("FUN_082175e0");
int gp_fstrm_probe(const char *path)
{
    gp_stream *s = 0;
    int r = 0;
    if (__builtin_expect(gp_fs_get()->Open(path, 0, 0, &s, 0) < 0, 1))
        r = -1;
    else
        s->Release();
    return r;
}
