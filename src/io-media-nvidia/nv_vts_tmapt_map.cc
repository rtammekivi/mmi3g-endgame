/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 _ZdlPv=0x08045420 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV5CBase, 0x082bb72c - 8");
__asm__(".set _ZTV10CVts_Tmapt, 0x082c0e04 - 8");

__asm__(".global FUN_08268260\n.set FUN_08268260, _ZN10CVts_Tmapt6sectorEi");
__asm__(".global FUN_08268280\n.set FUN_08268280, _ZN10CVts_Tmapt7discontEi");
struct sr_title;

struct sr_stream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void check(const char *id, int n);
    virtual unsigned u32();
    virtual unsigned short u16();
    virtual unsigned char byte();
    virtual void v8();
    virtual int read(int n);
    virtual void v10();
    virtual void v11();
    virtual void skip(int n);
    virtual void advance(int n);
    virtual void v14();
    virtual void seek(unsigned off, int whence);
};

struct CBase {
    sr_title *const owner;
    CBase(sr_title *o) : owner(o) {}
    virtual ~CBase() {}
    virtual sr_title *title();
    virtual void o3();
};

struct CVts_Tmapt : CBase {
    int vts;
    unsigned char unit;
    unsigned short count;
    unsigned map[0x1000];
    CVts_Tmapt(sr_title *o);
    void reset() throw();
    void load(sr_stream *p, unsigned n) throw(int);
    unsigned sector(int i);
    unsigned discont(int i);
};

unsigned CVts_Tmapt::sector(int i)
{
    return map[i] & 0x7fffffff;
}

unsigned CVts_Tmapt::discont(int i)
{
    return (map[i] >> 31) & 1;
}

void tm_dtor(void **p) __asm__("FUN_082682a0");
void tm_dtor(void **p)
{
    *p = (void *)0x082bb72c;
}

void tm_delete(void *p) __asm__("_ZdlPv");
void tm_dtor_delete(void **p) __asm__("FUN_082682c0");
void tm_dtor_delete(void **p)
{
    *p = (void *)0x082bb72c;
    tm_delete(p);
}
