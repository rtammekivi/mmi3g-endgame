/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct CNvDescriptorListener;
struct CNvDescriptorParser;

typedef int (CNvDescriptorParser::*ft_dp_handler)(CNvDescriptor *d);

struct CNvDescriptorParser {
    virtual void key();
    int Parse(CNvDescriptor *d) __asm__("FUN_081b0f80");
    int Unknown(CNvDescriptor *d) __asm__("FUN_081b1000");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::Parse(CNvDescriptor *d)
{
    if (!listener)
        return (int)0x8000000a;
    unsigned char *p = d->getData();
    if (!p)
        return (int)0x8000000a;
    return (this->*table[*p])(d);
}

int CNvDescriptorParser::Unknown(CNvDescriptor *d)
{
    return (int)0x8000000a;
}
