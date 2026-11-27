/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c _ZdlPv=0x08045420 */
extern "C" int atexit(void (*f)(void));
extern "C" void *_Znaj(unsigned int n);
void operator delete(void *p) throw();

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

void nv_trace_nop(nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
void ft_ts_trace_tcf(void) __asm__("FUN_081c0220");

static inline nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(ft_ts_trace_tcf);
    }
    return &nv_trace_obj;
}

extern const char s_on_td[] __asm__("s_082ba058");

struct CNvTransportSectionFilter;

struct CNvTransportParser {
    int OnTDSection(CNvTransportSectionFilter *f) __asm__("FUN_081b0820");
    int OnNoSection(CNvTransportSectionFilter *f) __asm__("FUN_081b08c0");
};

int CNvTransportParser::OnTDSection(CNvTransportSectionFilter *f)
{
    nv_trace_nop(nv_trace_get(), 3, s_on_td);
    return 0;
}

int CNvTransportParser::OnNoSection(CNvTransportSectionFilter *f)
{
    return 0;
}

class CNvDescriptor;
struct INvDescriptorListener;
struct CNvDescriptorParser;

typedef int (CNvDescriptorParser::*ft_dp_handler)(CNvDescriptor *d);

struct CNvDescriptorParser {
    CNvDescriptorParser(INvDescriptorListener *l);
    virtual int Parse(CNvDescriptor *d);
    int Unknown(CNvDescriptor *d) __asm__("FUN_081b1000");
    int OnVideoStream(CNvDescriptor *d) __asm__("FUN_081b11e0");
    int OnAudioStream(CNvDescriptor *d) __asm__("FUN_081b13c0");
    int OnHierarchy(CNvDescriptor *d) __asm__("FUN_081b15c0");
    int OnRegistration(CNvDescriptor *d) __asm__("FUN_081b17e0");
    int OnAlignment(CNvDescriptor *d) __asm__("FUN_081b19a0");
    int OnBgGrid(CNvDescriptor *d) __asm__("FUN_081b1b60");
    int OnVideoWindow(CNvDescriptor *d) __asm__("FUN_081b1d20");
    int OnCA(CNvDescriptor *d) __asm__("FUN_081b1f40");
    int OnTag10(CNvDescriptor *d) __asm__("FUN_081b2260");
    int OnTag11(CNvDescriptor *d) __asm__("FUN_081b2540");
    int OnTag12(CNvDescriptor *d) __asm__("FUN_081b2720");
    int OnTag13(CNvDescriptor *d) __asm__("FUN_081b2940");
    int OnTag14(CNvDescriptor *d) __asm__("FUN_081b2be0");
    int OnTag15(CNvDescriptor *d) __asm__("FUN_081b2d80");
    int OnTag16(CNvDescriptor *d) __asm__("FUN_081b2f40");
    int OnTag17(CNvDescriptor *d) __asm__("FUN_081b3000");
    int OnTag18(CNvDescriptor *d) __asm__("FUN_081b31c0");
    int OnTag64(CNvDescriptor *d) __asm__("FUN_081b3280");
    int OnTag65(CNvDescriptor *d) __asm__("FUN_081b3780");
    int OnTag66(CNvDescriptor *d) __asm__("FUN_081b3900");
    int OnTag67(CNvDescriptor *d) __asm__("FUN_081b3ac0");
    int OnTag68(CNvDescriptor *d) __asm__("FUN_081b3cc0");
    int OnTag69(CNvDescriptor *d) __asm__("FUN_081b40c0");
    int OnTag70(CNvDescriptor *d) __asm__("FUN_081b4580");
    int OnTag71(CNvDescriptor *d) __asm__("FUN_081b4760");
    int OnTag72(CNvDescriptor *d) __asm__("FUN_081b4b20");
    int OnTag73(CNvDescriptor *d) __asm__("FUN_081b5460");
    int OnTag74(CNvDescriptor *d) __asm__("FUN_081b55e0");
    int OnTag75(CNvDescriptor *d) __asm__("FUN_081b57e0");
    int OnTag76(CNvDescriptor *d) __asm__("FUN_081b5aa0");
    int OnTag77(CNvDescriptor *d) __asm__("FUN_081b5c40");
    int OnTag78(CNvDescriptor *d) __asm__("FUN_081b6de0");
    int OnTag79(CNvDescriptor *d) __asm__("FUN_081b7f80");
    int OnTag80(CNvDescriptor *d) __asm__("FUN_081b80a0");
    int OnTag81(CNvDescriptor *d) __asm__("FUN_081b83e0");
    int OnTag82(CNvDescriptor *d) __asm__("FUN_081b84c0");
    int OnTag83(CNvDescriptor *d) __asm__("FUN_081b8520");
    int OnTag84(CNvDescriptor *d) __asm__("FUN_081b8740");
    int OnTag85(CNvDescriptor *d) __asm__("FUN_081b8a80");
    int OnTag86(CNvDescriptor *d) __asm__("FUN_081b8c00");
    int OnTag87(CNvDescriptor *d) __asm__("FUN_081b91e0");
    int OnTag88(CNvDescriptor *d) __asm__("FUN_081b9860");
    int OnTag89(CNvDescriptor *d) __asm__("FUN_081b9be0");
    int OnTag90(CNvDescriptor *d) __asm__("FUN_081b9f40");
    int OnTag91(CNvDescriptor *d) __asm__("FUN_081ba3c0");
    int OnTag92(CNvDescriptor *d) __asm__("FUN_081ba760");
    int OnTag93(CNvDescriptor *d) __asm__("FUN_081bb140");
    int OnTag94(CNvDescriptor *d) __asm__("FUN_081bbbe0");
    int OnTag95(CNvDescriptor *d) __asm__("FUN_081bc0c0");
    int OnTag96(CNvDescriptor *d) __asm__("FUN_081bc280");
    int OnTag97(CNvDescriptor *d) __asm__("FUN_081bc440");
    int OnTag98(CNvDescriptor *d) __asm__("FUN_081bc660");
    int OnTag99(CNvDescriptor *d) __asm__("FUN_081bc960");
    int OnTag100(CNvDescriptor *d) __asm__("FUN_081bcc20");
    int OnTag102(CNvDescriptor *d) __asm__("FUN_081bd280");
    int OnTag103(CNvDescriptor *d) __asm__("FUN_081bd440");
    int OnTag104(CNvDescriptor *d) __asm__("FUN_081bd560");
    int OnTag105(CNvDescriptor *d) __asm__("FUN_081bd800");
    int OnTag106(CNvDescriptor *d) __asm__("FUN_081bdae0");
    int OnTag107(CNvDescriptor *d) __asm__("FUN_081bdca0");
    int OnTag108(CNvDescriptor *d) __asm__("FUN_081be1c0");
    int OnTag109(CNvDescriptor *d) __asm__("FUN_081be860");
    int OnTag110(CNvDescriptor *d) __asm__("FUN_081bed20");
    int OnTag111(CNvDescriptor *d) __asm__("FUN_081beea0");
    int OnTag112(CNvDescriptor *d) __asm__("FUN_081bef20");
    int OnTag113(CNvDescriptor *d) __asm__("FUN_081bef80");
    int OnTag114(CNvDescriptor *d) __asm__("FUN_081bf160");
    ft_dp_handler table[256];
    INvDescriptorListener *listener;
    int active;
};

CNvDescriptorParser::CNvDescriptorParser(INvDescriptorListener *l)
{
    active = 1;
    listener = l;
    for (unsigned i = 0; i <= 0xff; i++)
        table[i] = &CNvDescriptorParser::Unknown;
    table[2] = &CNvDescriptorParser::OnVideoStream;
    table[3] = &CNvDescriptorParser::OnAudioStream;
    table[4] = &CNvDescriptorParser::OnHierarchy;
    table[5] = &CNvDescriptorParser::OnRegistration;
    table[6] = &CNvDescriptorParser::OnAlignment;
    table[7] = &CNvDescriptorParser::OnBgGrid;
    table[8] = &CNvDescriptorParser::OnVideoWindow;
    table[9] = &CNvDescriptorParser::OnCA;
    table[10] = &CNvDescriptorParser::OnTag10;
    table[11] = &CNvDescriptorParser::OnTag11;
    table[12] = &CNvDescriptorParser::OnTag12;
    table[13] = &CNvDescriptorParser::OnTag13;
    table[14] = &CNvDescriptorParser::OnTag14;
    table[15] = &CNvDescriptorParser::OnTag15;
    table[16] = &CNvDescriptorParser::OnTag16;
    table[17] = &CNvDescriptorParser::OnTag17;
    table[18] = &CNvDescriptorParser::OnTag18;
    table[64] = &CNvDescriptorParser::OnTag64;
    table[65] = &CNvDescriptorParser::OnTag65;
    table[66] = &CNvDescriptorParser::OnTag66;
    table[67] = &CNvDescriptorParser::OnTag67;
    table[68] = &CNvDescriptorParser::OnTag68;
    table[69] = &CNvDescriptorParser::OnTag69;
    table[70] = &CNvDescriptorParser::OnTag70;
    table[71] = &CNvDescriptorParser::OnTag71;
    table[72] = &CNvDescriptorParser::OnTag72;
    table[73] = &CNvDescriptorParser::OnTag73;
    table[74] = &CNvDescriptorParser::OnTag74;
    table[75] = &CNvDescriptorParser::OnTag75;
    table[76] = &CNvDescriptorParser::OnTag76;
    table[77] = &CNvDescriptorParser::OnTag77;
    table[78] = &CNvDescriptorParser::OnTag78;
    table[79] = &CNvDescriptorParser::OnTag79;
    table[80] = &CNvDescriptorParser::OnTag80;
    table[81] = &CNvDescriptorParser::OnTag81;
    table[82] = &CNvDescriptorParser::OnTag82;
    table[83] = &CNvDescriptorParser::OnTag83;
    table[84] = &CNvDescriptorParser::OnTag84;
    table[85] = &CNvDescriptorParser::OnTag85;
    table[86] = &CNvDescriptorParser::OnTag86;
    table[87] = &CNvDescriptorParser::OnTag87;
    table[88] = &CNvDescriptorParser::OnTag88;
    table[89] = &CNvDescriptorParser::OnTag89;
    table[90] = &CNvDescriptorParser::OnTag90;
    table[91] = &CNvDescriptorParser::OnTag91;
    table[92] = &CNvDescriptorParser::OnTag92;
    table[93] = &CNvDescriptorParser::OnTag93;
    table[94] = &CNvDescriptorParser::OnTag94;
    table[95] = &CNvDescriptorParser::OnTag95;
    table[96] = &CNvDescriptorParser::OnTag96;
    table[97] = &CNvDescriptorParser::OnTag97;
    table[98] = &CNvDescriptorParser::OnTag98;
    table[99] = &CNvDescriptorParser::OnTag99;
    table[100] = &CNvDescriptorParser::OnTag100;
    table[102] = &CNvDescriptorParser::OnTag102;
    table[103] = &CNvDescriptorParser::OnTag103;
    table[104] = &CNvDescriptorParser::OnTag104;
    table[105] = &CNvDescriptorParser::OnTag105;
    table[106] = &CNvDescriptorParser::OnTag106;
    table[107] = &CNvDescriptorParser::OnTag107;
    table[108] = &CNvDescriptorParser::OnTag108;
    table[109] = &CNvDescriptorParser::OnTag109;
    table[110] = &CNvDescriptorParser::OnTag110;
    table[111] = &CNvDescriptorParser::OnTag111;
    table[112] = &CNvDescriptorParser::OnTag112;
    table[113] = &CNvDescriptorParser::OnTag113;
    table[114] = &CNvDescriptorParser::OnTag114;
}

extern char ft_idp_vt __asm__("d_082ba158");

struct ft_idp {
    void *vt;
};

void ft_idp_dtor2(ft_idp *p) __asm__("FUN_081b0f20");
void ft_idp_dtor2(ft_idp *p)
{
    p->vt = &ft_idp_vt;
}

void ft_idp_dtor1(ft_idp *p) __asm__("FUN_081b0f40");
void ft_idp_dtor1(ft_idp *p)
{
    p->vt = &ft_idp_vt;
}

void ft_idp_dtor0(ft_idp *p) __asm__("FUN_081b0f60");
void ft_idp_dtor0(ft_idp *p)
{
    p->vt = &ft_idp_vt;
    operator delete(p);
}

__asm__(".set _ZTV19CNvDescriptorParser, d_082b9cb8");
