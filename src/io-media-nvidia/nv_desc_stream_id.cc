/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct NvDescStreamId {
    int tag;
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
    virtual void l14();
    virtual void l15();
    virtual void l16();
    virtual void l17();
    virtual void l18();
    virtual void l19();
    virtual void l20();
    virtual void l21();
    virtual void l22();
    virtual void l23();
    virtual void l24();
    virtual void l25();
    virtual void l26();
    virtual void l27();
    virtual void l28();
    virtual void l29();
    virtual void l30();
    virtual void l31();
    virtual void l32();
    virtual void l33();
    virtual void l34();
    virtual int OnStreamId(NvDescStreamId *i);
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
    virtual int ParseStreamId(CNvDescriptor *d, NvDescStreamId *i);
    int OnStreamId(CNvDescriptor *d) __asm__("FUN_081b84c0");
    int OnTag83(CNvDescriptor *d) __asm__("FUN_081b8520");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseStreamId(CNvDescriptor *d, NvDescStreamId *i)
{
    unsigned char *p = d->getData();
    d->getLength();
    i->tag = p[2];
    return 0;
}

int CNvDescriptorParser::OnStreamId(CNvDescriptor *d)
{
    NvDescStreamId info;
    info.tag = 0;
    int r = ParseStreamId(d, &info);

    if (listener)
        listener->OnStreamId(&info);
    return r;
}

int CNvDescriptorParser::OnTag83(CNvDescriptor *d)
{
    return 0;
}

__asm__(".global FUN_081b8480\n.set FUN_081b8480, _ZN19CNvDescriptorParser13ParseStreamIdEP13CNvDescriptorP14NvDescStreamId");
