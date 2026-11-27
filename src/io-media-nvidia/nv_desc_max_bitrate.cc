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

struct NvDescMaxBitrate {
    int v[1];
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
    virtual int OnMaxBitrate(NvDescMaxBitrate *i);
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
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual int ParseMaxBitrate(CNvDescriptor *d, NvDescMaxBitrate *i);
    int OnMaxBitrate(CNvDescriptor *d) __asm__("FUN_081b2be0");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseMaxBitrate(CNvDescriptor *d, NvDescMaxBitrate *i)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 4)
        return (int)0x8000000a;
    CNvBitReader br(p + 2, len - 2);
    br.Skip(2);
    i->v[0] = br.Read(22);
    return 0;
}

int CNvDescriptorParser::OnMaxBitrate(CNvDescriptor *d)
{
    NvDescMaxBitrate info;
    info.v[0] = 0;
    int r = ParseMaxBitrate(d, &info);

    if (listener)
        listener->OnMaxBitrate(&info);
    return r;
}

__asm__(".set _ZN12CNvBitReaderC1EPKhj, FUN_08231840\n"
        ".set _ZN12CNvBitReaderD1Ev, FUN_08231880\n"
        ".global FUN_081b2aa0\n.set FUN_081b2aa0, _ZN19CNvDescriptorParser15ParseMaxBitrateEP13CNvDescriptorP16NvDescMaxBitrate");
