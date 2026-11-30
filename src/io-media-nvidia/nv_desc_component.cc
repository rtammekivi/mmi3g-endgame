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

struct NvDescComponent {
    int stream_content;
    int component_type;
    int component_tag;
    char lang[4];
    NvDescString text;
};

struct CNvDescriptorParser {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int ParseComponent(CNvDescriptor *d, NvDescComponent *i);
    int ConvertString(NvDescString *s, unsigned len, unsigned char *src) __asm__("FUN_081b5b00");
};

int CNvDescriptorParser::ParseComponent(CNvDescriptor *d, NvDescComponent *const i)
{
    unsigned char *p = d->getData();

    d->getLength();
    i->stream_content = p[2] & 0xf;
    i->component_type = p[3];
    i->component_tag = p[4];
    memcpy(i->lang, p + 5, 3);
    unsigned n = p[1] - 6;
    if (n)
        ConvertString(&i->text, n, p + 8);
    return 0;
}

__asm__(".global FUN_081b7fe0\n.set FUN_081b7fe0, _ZN19CNvDescriptorParser14ParseComponentEP13CNvDescriptorP15NvDescComponent");
