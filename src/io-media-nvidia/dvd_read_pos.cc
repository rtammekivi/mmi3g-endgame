/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 strchr=0x08045d50 strncpy=0x0804575c __movstr_i4_odd=0x0804527c */
extern "C" char *strchr(const char *s, int c);
extern "C" char *strncpy(char *d, const char *s, unsigned n) throw();

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct CNvParseFile {
    struct ICallback {
        virtual int Read();
        virtual ~ICallback() {}
    };
    ~CNvParseFile();
    char d[0x44];
};

struct ud_ext {
    int x0;
    int x4;
    int x8;
    int len;
    int size;
    int lba;
    int x18;
    int off;
};

struct ud_node {
    char name[0xfc];
    ud_ext ext;
};

struct CNvUdf : CNvParseFile::ICallback {
    CNvUdf(int a);
    virtual void key();
    int ReadVds(ud_node *info);
    int Find(ud_node *d, const char *name, ud_node *o);
    int x4;
    CNvParseFile file;
};

__asm__(".set _ZN12CNvParseFileD1Ev, FUN_08182a40");
__asm__(".set _ZTVN12CNvParseFile9ICallbackE, 0x082a8c24");
__asm__(".set _ZTV6CNvUdf, 0x082b8274");
__asm__(".set _ZN6CNvUdfC1Ei, FUN_0817fda0");
__asm__(".set _ZN6CNvUdf7ReadVdsEP7ud_node, FUN_0817fe60");
__asm__(".set _ZN6CNvUdf4FindEP7ud_nodePKcS1_, FUN_08180140");

struct DvdDrive {
    void *vt;
    char cb[4];
};

int dvd_read_pos(DvdDrive *d, const char *path, int *lba, int *len) __asm__("FUN_080c94c0");
int dvd_read_pos(DvdDrive *const d, const char *path, int *lba, int *len)
{
    CNvUdf udf((int)d->cb);
    ud_node info;
    int r = udf.ReadVds(&info);
    if (NV_FAILED(r))
        return r;
    const char *p = path;
    const char *s;
    ud_node e;
    char buf[260];
    while ((s = strchr(p, '/')) != 0) {
        int n = s - p;
        strncpy(buf, p, n);
        buf[n] = 0;
        r = udf.Find(&info, buf, &e);
        if (NV_SUCCEEDED(r))
            info = e;
        p = s + 1;
    }
    r = udf.Find(&info, p, &e);
    if (NV_FAILED(r))
        return r;
    *lba = e.ext.lba + e.ext.len;
    *len = e.ext.size;
    return 0;
}
