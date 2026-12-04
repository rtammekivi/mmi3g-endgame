/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-reorder-blocks */

struct NvtiWriter;
struct NvtiWriterVt {
    void (*put_u8)(NvtiWriter *w, unsigned char v, unsigned char *out);
    void (*put_u16)(NvtiWriter *w, unsigned short v, unsigned char *out);
    void (*put_u32)(NvtiWriter *w, unsigned v, unsigned char *out);
    void (*put_u64)(NvtiWriter *w, unsigned long long v, unsigned char *out);
    void *put_s[5];
    void *put_str;
    unsigned char (*get_u8)(NvtiWriter *w, const unsigned char *in);
    unsigned short (*get_u16)(NvtiWriter *w, const unsigned char *in);
    unsigned (*get_u32)(NvtiWriter *w, const unsigned char *in);
    unsigned long long (*get_u64)(NvtiWriter *w, const unsigned char *in);
};
struct NvtiWriter {
    NvtiWriterVt *vt;
};

struct NvtiRep {
    unsigned len;
    unsigned cap;
    int ref;
};

struct NvtiUstr {
    unsigned short *p;
    unsigned length() const { return (&((const NvtiRep *)p)[-1])->len; }
    const unsigned short *c_str() const __asm__("FUN_080ba500");
    void resize(unsigned n, unsigned short c) __asm__("FUN_080ba9a0");
    void leak_hard() __asm__("FUN_080afe00");
    unsigned short &operator[](unsigned i)
    {
        if (!(((int *)p)[-1] < 0))
            leak_hard();
        return p[i];
    }
};

extern const char nvti_str_terminal __asm__("d_08380540");

struct NvtiStr {
    char *p;
    unsigned length() const { return (&((const NvtiRep *)p)[-1])->len; }
    const char *c_str() const
    {
        unsigned n = length();
        p[n] = nvti_str_terminal;
        return p;
    }
};

void nvti_put_ustr(NvtiWriter *w, const NvtiUstr &s, unsigned char *out) __asm__("FUN_0817e3e0");
void nvti_put_ustr(NvtiWriter *w, const NvtiUstr &s, unsigned char *out)
{
    unsigned len = s.length();
    w->vt->put_u32(w, len, out);
    const unsigned short *d = s.c_str();
    unsigned char *o = out + 4;
    for (unsigned i = 0; i < len; i++) {
        w->vt->put_u16(w, *d++, o);
        o += 2;
    }
}
