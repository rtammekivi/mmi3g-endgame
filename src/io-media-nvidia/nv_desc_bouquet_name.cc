/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct NvDescString;

struct CNvDescriptorParser {
    virtual void v0();
    virtual int ParseBouquetName(CNvDescriptor *d, NvDescString *s);
    int ConvertString(NvDescString *s, unsigned len, unsigned char *src) __asm__("FUN_081b5b00");
};

int CNvDescriptorParser::ParseBouquetName(CNvDescriptor *d, NvDescString *s)
{
    unsigned char *p = d->getData();

    d->getLength();
    return ConvertString(s, p[1], p + 2);
}

__asm__(".global FUN_081b4700\n.set FUN_081b4700, _ZN19CNvDescriptorParser16ParseBouquetNameEP13CNvDescriptorP12NvDescString");
