/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c _ZNSs4_Rep11_S_terminalE=0x08380540 */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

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
    bool leaked() const { return ref < 0; }
};

struct NvtiUstr {
    unsigned short *p;
    unsigned length() const { return (&((const NvtiRep *)p)[-1])->len; }
    const unsigned short *c_str() const __asm__("FUN_080ba500");
    void resize(unsigned n, unsigned short c) __asm__("FUN_080ba9a0");
    void leak_hard() __asm__("FUN_080afe00");
    unsigned short &operator[](unsigned i)
    {
        if (!(&((NvtiRep *)p)[-1])->leaked())
            leak_hard();
        return p[i];
    }
};

extern const char nvti_str_terminal __asm__("_ZNSs4_Rep11_S_terminalE") __attribute__((weak));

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

void nvti_put_str(NvtiWriter *w, const NvtiStr &s, unsigned char *out) __asm__("FUN_0817e460");
void nvti_put_str(NvtiWriter *w, const NvtiStr &s, unsigned char *out)
{
    memcpy(out, s.c_str(), s.length() + 1);
}

unsigned char nvti_get_u8(NvtiWriter *w, const unsigned char *in) __asm__("FUN_0817e4a0");
unsigned char nvti_get_u8(NvtiWriter *w, const unsigned char *in)
{
    return *in;
}

unsigned short nvti_get_be16(NvtiWriter *w, const unsigned char *in) __asm__("FUN_0817e4c0");
unsigned short nvti_get_be16(NvtiWriter *w, const unsigned char *in)
{
    unsigned short v;
    ((unsigned char *)&v)[0] = in[1];
    ((unsigned char *)&v)[1] = in[0];
    return v;
}

unsigned nvti_get_be32(NvtiWriter *w, const unsigned char *in) __asm__("FUN_0817e4e0");
unsigned nvti_get_be32(NvtiWriter *w, const unsigned char *in)
{
    unsigned v;
    unsigned char *pv = (unsigned char *)&v;
    for (int i = 0; i < 4; i++)
        pv[i] = in[3 - i];
    return v;
}

unsigned long long nvti_get_be64(NvtiWriter *w, const unsigned char *in) __asm__("FUN_0817e500");
unsigned long long nvti_get_be64(NvtiWriter *w, const unsigned char *in)
{
    unsigned long long v;
    unsigned char *pv = (unsigned char *)&v;
    for (int i = 0; i < 8; i++)
        pv[i] = in[7 - i];
    return v;
}

signed char nvti_get_s8(NvtiWriter *w, const unsigned char *in) __asm__("FUN_0817e520");
signed char nvti_get_s8(NvtiWriter *w, const unsigned char *in)
{
    return *in;
}

short nvti_get_s16(NvtiWriter *w, const unsigned char *in) __asm__("FUN_0817e540");
short nvti_get_s16(NvtiWriter *w, const unsigned char *in)
{
    return w->vt->get_u16(w, in);
}

int nvti_get_s32(NvtiWriter *w, const unsigned char *in) __asm__("FUN_0817e560");
int nvti_get_s32(NvtiWriter *w, const unsigned char *in)
{
    return w->vt->get_u32(w, in);
}

long long nvti_get_s64(NvtiWriter *w, const unsigned char *in) __asm__("FUN_0817e580");
long long nvti_get_s64(NvtiWriter *w, const unsigned char *in)
{
    return w->vt->get_u64(w, in);
}

void nvti_get_ustr(NvtiWriter *w, NvtiUstr &s, const unsigned char *in) __asm__("FUN_0817e5a0");
void nvti_get_ustr(NvtiWriter *w, NvtiUstr &s, const unsigned char *in)
{
    unsigned len = w->vt->get_u32(w, in);
    s.resize(len, 0);
    unsigned i = 0;
    if (i < len) {
        const unsigned char *q = in + 4;
        do {
            s[i] = w->vt->get_u16(w, q);
            q += 2;
            i++;
        } while (i < len);
    }
}
