/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct NvDescString {
    char *s;
};

struct NvDescNamePair {
    int id;
    NvDescString a;
    NvDescString b;
};

struct CNvDescriptorParser {
    virtual void v0();
    virtual int ParseNamePair(CNvDescriptor *d, NvDescNamePair *i);
    int ConvertString(NvDescString *s, unsigned len, unsigned char *src) __asm__("FUN_081b5b00");
};

int CNvDescriptorParser::ParseNamePair(CNvDescriptor *d, NvDescNamePair *const i)
{
    unsigned char *p = d->getData();

    d->getLength();
    i->id = p[2];
    unsigned n = p[3];
    ConvertString(&i->a, n, p + 4);
    ConvertString(&i->b, p[n + 4], p + n + 5);
    return 0;
}

__asm__(".global FUN_081b4aa0\n.set FUN_081b4aa0, _ZN19CNvDescriptorParser13ParseNamePairEP13CNvDescriptorP14NvDescNamePair");
