/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned n);

class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
};

struct NvDescString {
    char *s;
};

struct NvDescShortEvent {
    char lang[4];
    NvDescString name;
    NvDescString text;
};

struct CNvDescriptorParser {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int ParseShortEvent(CNvDescriptor *d, NvDescShortEvent *i);
    int ConvertString(NvDescString *s, unsigned len, unsigned char *src) __asm__("FUN_081b5b00");
};

int CNvDescriptorParser::ParseShortEvent(CNvDescriptor *d, NvDescShortEvent *const i)
{
    unsigned char *p = d->getData();

    if (d->getLength() <= 5)
        return (int)0x8000000a;
    memcpy(i->lang, p + 2, 3);
    unsigned n = p[5];
    ConvertString(&i->name, n, p + 6);
    ConvertString(&i->text, p[n + 6], p + n + 7);
    return 0;
}

__asm__(".global FUN_081b5ba0\n.set FUN_081b5ba0, _ZN19CNvDescriptorParser15ParseShortEventEP13CNvDescriptorP16NvDescShortEvent");
