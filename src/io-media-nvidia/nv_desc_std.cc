/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct CNvBitReader {
    CNvBitReader(const unsigned char *p, unsigned len);
    ~CNvBitReader();
    unsigned Read(int bits) __asm__("FUN_082318a0");
    void Skip(int bits) __asm__("FUN_08231960");
    char d[20];
};

struct NvDescSmoothingBuffer {
    int v[2];
};

struct NvDescStd {
    int leak_valid;
};

struct CNvDescriptorListener {
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual void l11();
    virtual void l12();
    virtual void l13();
    virtual int OnSmoothingBuffer(NvDescSmoothingBuffer *i);
    virtual int OnStd(NvDescStd *i);
};

struct CNvDescriptorParser;

typedef int (CNvDescriptorParser::*ft_dp_handler)(CNvDescriptor *d);

struct CNvDescriptorParser {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void p0();
    virtual void p1();
    virtual void p2();
    virtual void p3();
    virtual void p4();
    virtual void p5();
    virtual void p6();
    virtual void p7();
    virtual void p8();
    virtual void p9();
    virtual void p10();
    virtual void p11();
    virtual void p12();
    virtual void p13();
    virtual int ParseSmoothingBuffer(CNvDescriptor *d, NvDescSmoothingBuffer *i);
    virtual int ParseStd(CNvDescriptor *d, NvDescStd *i);
    int OnSmoothingBuffer(CNvDescriptor *d) __asm__("FUN_081b2f40");
    int OnStd(CNvDescriptor *d) __asm__("FUN_081b3000");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseSmoothingBuffer(CNvDescriptor *d, NvDescSmoothingBuffer *i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 7)
        return (int)0x8000000a;
    CNvBitReader br(p + 2, len - 2);
    br.Skip(2);
    i->v[0] = br.Read(22);
    br.Skip(2);
    i->v[1] = br.Read(22);
    return 0;
}

int CNvDescriptorParser::OnSmoothingBuffer(CNvDescriptor *d)
{
    NvDescSmoothingBuffer info;
    info.v[0] = 0;
    info.v[1] = 0;
    int r = ParseSmoothingBuffer(d, &info);

    if (listener)
        listener->OnSmoothingBuffer(&info);
    return r;
}

int CNvDescriptorParser::ParseStd(CNvDescriptor *d, NvDescStd *i)
{
    unsigned char *p = d->getData();

    if (d->getLength() <= 2)
        return (int)0x8000000a;
    i->leak_valid = p[2] & 1;
    return 0;
}

int CNvDescriptorParser::OnStd(CNvDescriptor *d)
{
    NvDescStd info;
    info.leak_valid = 0;
    int r = ParseStd(d, &info);

    if (listener)
        listener->OnStd(&info);
    return r;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".global FUN_081b2de0\n.set FUN_081b2de0, _ZN19CNvDescriptorParser20ParseSmoothingBufferEP13CNvDescriptorP21NvDescSmoothingBuffer\n"
        ".global FUN_081b2fa0\n.set FUN_081b2fa0, _ZN19CNvDescriptorParser8ParseStdEP13CNvDescriptorP9NvDescStd");
