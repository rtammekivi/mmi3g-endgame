/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _ZTV15CGMapRGSStyleDB=0x0983992c _ZN15CGMapRGSStyleDBC2EP18CGMapStyleProviderPKc=0x08d55838 _ZN11CIconFinderC1EP12CIconLibrary=0x08d1c404 _ZN8CIconKeyC1Ei=0x08d1c1c8 _ZN14CGMapSignFontsC1Ev=0x08d04404 _ZN9CGMapRectC1ERK14CGMapRectPointS2_=0x080bc2a0 */
#pragma interface

class CIconLibrary;

class CIconFinder {
public:
    CIconFinder(CIconLibrary *library);

private:
    int m_0[2];
};

class CIconKey {
public:
    CIconKey(int parts);
    void set(const char *name, int part) __asm__("FUN_08d1c220");

private:
    int m_0[3];
};

class CGMapSignFonts {
public:
    CGMapSignFonts();

private:
    int m_0[4];
};

struct CGMapRectPoint {
    CGMapRectPoint() : m_x(0), m_y(0) {}
    CGMapRectPoint(int x, int y) : m_x(x), m_y(y) {}
    ~CGMapRectPoint() {}
    CGMapRectPoint &operator=(const CGMapRectPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    int m_x;
    int m_y;
};

struct CGMapRect {
    CGMapRect(const CGMapRectPoint &position, const CGMapRectPoint &size);

    CGMapRectPoint m_position;
    CGMapRectPoint m_size;
};

class CGMapStyleProvider {
public:
    int hasStyles() const __asm__("FUN_08d1f0e4");
    CIconLibrary *library() const { return m_library; }

private:
    int m_0[8];
    CIconLibrary *m_library;
};

class CGMapRGSStyleDB {
public:
    CGMapRGSStyleDB(CGMapStyleProvider *provider, const char *name);
    virtual ~CGMapRGSStyleDB();

private:
    CGMapStyleProvider *m_provider;
    CIconFinder m_finder;
    CIconKey m_key;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
    int m_34;
    int m_38;
    int m_3c;
    int m_40;
    int m_44;
    CGMapSignFonts m_fonts;
    int m_58;
    bool m_5c;
    CGMapRect m_signArea;
    CGMapRectPoint m_signOffsets[2];
    short m_80;
    CGMapRectPoint m_84;
    int m_8c;
    int m_90;
    int m_94;
    int m_98;
    int m_9c;
    int m_a0;
    int m_a4;
    int m_a8;
    int m_ac;
    int m_b0;
    int m_b4;
    int m_b8;
    int m_bc;
    int m_c0;
    int m_c4;
    int m_c8;
    int m_cc;
    int m_d0;
    int m_d4;
    unsigned char m_configuration;
    int m_dc;
    int m_e0;
    int m_e4;
};

static inline CGMapRect defaultArea()
{
    const CGMapRectPoint position(180, 10);
    const CGMapRectPoint size(15, 150);
    return CGMapRect(position, size);
}

CGMapRGSStyleDB::CGMapRGSStyleDB(CGMapStyleProvider *provider, const char *name)
    : m_provider(provider), m_finder(provider->library()), m_key(5), m_1c(0), m_20(0), m_24(0), m_28(0), m_2c(0),
      m_30(0), m_34(0), m_38(0), m_3c(0), m_40(0), m_44(0), m_58(0), m_5c(true), m_signArea(defaultArea()), m_80(0), m_84(0, 0), m_8c(0), m_90(0), m_94(0), m_98(0), m_9c(0), m_a0(0),
      m_a4(0), m_a8(0), m_ac(0), m_b0(0), m_b4(0), m_b8(0), m_bc(0), m_c0(0), m_c4(0), m_c8(0), m_cc(0), m_d0(0),
      m_d4(0), m_configuration(0), m_dc(0), m_e0(0), m_e4(0)
{
    m_signOffsets[0] = m_signOffsets[1] = CGMapRectPoint(0, 0);
    if (m_provider->hasStyles())
        m_key.set(name, 0);
}
