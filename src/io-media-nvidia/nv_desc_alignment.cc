/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct NvDescVideoStream {
    int v[8];
};

struct NvDescAudioStream {
    int v[4];
};

struct NvDescHierarchy {
    int v[4];
};

struct NvDescRegistration;

struct NvDescAlignment {
    int type;
};

struct NvDescBgGrid {
    int v[3];
};

struct NvDescVideoWindow {
    int v[3];
};

struct CNvDescriptorListener {
    virtual int OnVideoStream(NvDescVideoStream *i);
    virtual int OnAudioStream(NvDescAudioStream *i);
    virtual int OnHierarchy(NvDescHierarchy *i);
    virtual int OnRegistration(NvDescRegistration *i);
    virtual int OnAlignment(NvDescAlignment *i);
    virtual int OnBgGrid(NvDescBgGrid *i);
    virtual int OnVideoWindow(NvDescVideoWindow *i);
};

struct CNvDescriptorParser;

typedef int (CNvDescriptorParser::*ft_dp_handler)(CNvDescriptor *d);

struct CNvDescriptorParser {
    virtual int Parse(CNvDescriptor *d);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int ParseVideoStream(CNvDescriptor *d, NvDescVideoStream *i);
    virtual int ParseAudioStream(CNvDescriptor *d, NvDescAudioStream *i);
    virtual int ParseHierarchy(CNvDescriptor *d, NvDescHierarchy *i);
    virtual int ParseRegistration(CNvDescriptor *d, NvDescRegistration *i);
    virtual int ParseAlignment(CNvDescriptor *d, NvDescAlignment *i);
    virtual int ParseBgGrid(CNvDescriptor *d, NvDescBgGrid *i);
    virtual int ParseVideoWindow(CNvDescriptor *d, NvDescVideoWindow *i);
    int OnAlignment(CNvDescriptor *d) __asm__("FUN_081b19a0");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::ParseAlignment(CNvDescriptor *d, NvDescAlignment *i)
{
    unsigned char *p = d->getData();

    if (d->getLength() <= 2)
        return (int)0x8000000a;
    i->type = p[3];
    return 0;
}

int CNvDescriptorParser::OnAlignment(CNvDescriptor *d)
{
    NvDescAlignment info;
    info.type = 0;
    int r = ParseAlignment(d, &info);

    if (listener)
        listener->OnAlignment(&info);
    return r;
}

__asm__(".global FUN_081b1940\n.set FUN_081b1940, _ZN19CNvDescriptorParser14ParseAlignmentEP13CNvDescriptorP15NvDescAlignment");
