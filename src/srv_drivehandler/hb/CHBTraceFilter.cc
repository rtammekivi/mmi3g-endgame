/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZdlPv=0x08054dcc _ZN14CHBTraceOutputC2Ev=0x0805fdd8 _ZN14CHBTraceOutputD2Ev=0x0805fdf0 _ZN13CHBTraceInputC2Ev=0x0805fd74 _ZN13CHBTraceInputD2Ev=0x0805fd8c _ZTV14CHBTraceFilter=0x08078284 _ZN14CHBTraceFilterC1Ev=0x0805e164 _ZN14CHBTraceFilterD2Ev=0x0805e198 _ZN14CHBTraceFilterD1Ev=0x0805e1d8 _ZN14CHBTraceFilterD0Ev=0x0805e218 _ZThn4_N14CHBTraceFilterD1Ev=0x0805e1cc _ZThn4_N14CHBTraceFilterD0Ev=0x0805e20c */
class CHBTraceOutput {
public:
    CHBTraceOutput();
    virtual ~CHBTraceOutput();
    virtual void write() = 0;
    virtual void flush() = 0;
    virtual void accept();
    virtual void close() = 0;
};

class CHBTraceInput {
public:
    CHBTraceInput();
    virtual ~CHBTraceInput();
    virtual void read() = 0;
    virtual void open() = 0;
    virtual void accept();
    virtual void close() = 0;
};

class CHBTraceFilter : public CHBTraceOutput, public CHBTraceInput {
public:
    CHBTraceFilter();
    virtual void accept();
    virtual ~CHBTraceFilter();
};

CHBTraceFilter::CHBTraceFilter()
{
}

CHBTraceFilter::~CHBTraceFilter()
{
}
