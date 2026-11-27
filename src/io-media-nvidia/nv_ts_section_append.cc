/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *, const void *, unsigned) throw();

template <class T> inline const T &ft_min(const T &a, const T &b)
{
    if (b < a)
        return b;
    return a;
}

struct CNvCrc {
    void Reset();
    void Update(const unsigned char *p, int n);
    int Get();
    int Compute(const unsigned char *b, const unsigned char *e)
    {
        Reset();
        Update(b, e - b);
        return Get();
    }
    char d[1];
};

struct CNvTransportSectionFilter;

struct CNvSectionCallback {
    virtual void OnSection(CNvTransportSectionFilter *f) = 0;
};

struct CNvTransportSectionFilter {
    virtual void key();
    void Append(const unsigned char *data, unsigned len);
    unsigned char buf[0x1800];
    unsigned fill;
    int pid;
    int cc;
    int start;
    int table_id;
    int syntax;
    unsigned length;
    int version;
    int current;
    int number;
    int last;
    CNvSectionCallback *cb;
    CNvCrc crc;
};

void CNvTransportSectionFilter::Append(const unsigned char *data, unsigned len)
{
    unsigned remain = length - fill + 3;
    unsigned n = ft_min(remain, len);

    if (n > sizeof(buf))
        return;
    if (n) {
        memcpy(buf + fill, data, n);
        fill += n;
    }
    if (fill == length + 3) {
        const unsigned char *e = buf + fill;
        if (crc.Compute(buf, e) == 0 && cb)
            cb->OnSection(this);
    }
}

__asm__(".set _ZN6CNvCrc5ResetEv, FUN_0824b9e0\n"
        ".set _ZN6CNvCrc6UpdateEPKhi, FUN_0824b920\n"
        ".set _ZN6CNvCrc3GetEv, FUN_0824b9a0\n"
        ".global FUN_081a6300\n.set FUN_081a6300, _ZN25CNvTransportSectionFilter6AppendEPKhj");
