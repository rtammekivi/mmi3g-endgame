/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
class CNvDescriptor {
public:
    unsigned getLength() const __asm__("FUN_08113b40");
    unsigned char *getData() __asm__("FUN_08113b60");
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
    virtual void l35();
    virtual void l36();
    virtual void l37();
    virtual void l38();
    virtual void l39();
    virtual void l40();
    virtual void l41();
    virtual void l42();
    virtual void l43();
    virtual void l44();
    virtual void l45();
    virtual void l46();
    virtual void l47();
    virtual void l48();
    virtual void l49();
    virtual void l50();
    virtual void l51();
    virtual void l52();
    virtual void l53();
    virtual void l54();
    virtual void l55();
    virtual void l56();
    virtual void l57();
    virtual void l58();
    virtual void l59();
    virtual void l60();
    virtual void l61();
    virtual void l62();
    virtual void l63();
    virtual void l64();
    virtual int OnAdaptField(unsigned *id);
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual int ParseAdaptField(CNvDescriptor *d, unsigned *id);
    int OnTag111(CNvDescriptor *d) __asm__("FUN_081beea0");
    int OnAdaptField(CNvDescriptor *d) __asm__("FUN_081bef20");
    int OnTag113(CNvDescriptor *d) __asm__("FUN_081bef80");
    ft_dp_handler table[256];
    CNvDescriptorListener *listener;
};

int CNvDescriptorParser::OnTag111(CNvDescriptor *d)
{
    return 0;
}

int CNvDescriptorParser::ParseAdaptField(CNvDescriptor *d, unsigned *id)
{
    unsigned char *p = d->getData();
    unsigned len = d->getLength();

    if (len <= 2)
        return (int)0x8000000a;
    *id = p[2];
    return 0;
}

int CNvDescriptorParser::OnAdaptField(CNvDescriptor *d)
{
    unsigned id = 0;
    int r = ParseAdaptField(d, &id);

    if (listener)
        listener->OnAdaptField(&id);
    return r;
}

int CNvDescriptorParser::OnTag113(CNvDescriptor *d)
{
    return 0;
}

__asm__(".global FUN_081beec0\n"
        ".set FUN_081beec0, _ZN19CNvDescriptorParser15ParseAdaptFieldEP13CNvDescriptorPj");
