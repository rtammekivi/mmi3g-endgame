/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CStringListC1Ev=0x080642b0 sscanf=0x0804b4d8 */
#include "CASWDLString.h"

extern "C" int sscanf(const char *text, const char *format, ...);
extern const char s_indexFormat[] __asm__("s_095ca190");
extern int s_isSimulated __asm__("d_09a394f0");

struct CStringList {
    void append(const CHBString &item) __asm__("FUN_08064d54");
};

struct CByteList {
    void append(const unsigned char &item) __asm__("FUN_08066ae0");
};

struct CIntList {
    void append(const int &item) __asm__("FUN_0806bec8");
    void add(int item) { append(item); }
    void resize(int size, const int &item) __asm__("FUN_0814b1e0");
};

struct CSwdlModule {
    CASWDLString name() const __asm__("FUN_08609eac");
    int device() const { return m_device; }
    int m_0[9];
    int m_device;
};

struct CSwdlImage {
    CASWDLString name() const __asm__("FUN_08609e88");
    unsigned char index() const { return m_index; }
    int m_0[4];
    unsigned char m_index;
};

struct CSwdlPersistence {
    int hasKey(const CASWDLString &key) __asm__("FUN_086e19e4");
    CASWDLString applicationKey(const CASWDLString &module, const CSwdlImage &image, int device) __asm__("FUN_086e1760");
    int read(const CASWDLString &module, const CASWDLString &image, unsigned char index, int device, const CASWDLString &key,
        const CASWDLString &name, CASWDLString &value) __asm__("FUN_086e1a94");
};

class CSwdlHardwareInfo {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual const CASWDLString &index();
};

struct CSwdlConfiguration {
    CSwdlHardwareInfo *hardware() __asm__("FUN_08677100");
    CSwdlPersistence *persistence() __asm__("FUN_08677a48");
};

CSwdlConfiguration *swdlConfiguration() __asm__("FUN_08681224");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");

struct CSwdlImageInfo {
    CASWDLString m_name;
    unsigned m_address;
    int m_10;
    int m_type;
    int m_isHidden;
};

struct CSwdlImageInfos {
    int count() const __asm__("FUN_086aba9c");
    CSwdlImageInfo &at(int index) const __asm__("FUN_086abd48");
};

unsigned fpgaVersion(unsigned address) __asm__("FUN_086d22f4");
unsigned iocVersion(unsigned address) __asm__("FUN_086d2078");

struct CSwdlVersionReader {
    unsigned startupVersion(unsigned address) __asm__("FUN_086d1fbc");
    CASWDLString versionFile(const CSwdlImageInfo &image) __asm__("FUN_086d1b00");
    unsigned readVersion(const CASWDLString &name) __asm__("FUN_086d1b78");
    void collect(CStringList &names, CByteList &indices, CIntList &states, CIntList &versions) __asm__("FUN_086d2fd0");
    int m_0;
    CSwdlImageInfos m_images;
};

void CSwdlVersionReader::collect(CStringList &names, CByteList &indices, CIntList &states, CIntList &versions)
{
    CSwdlHardwareInfo *hardware = swdlConfiguration()->hardware();
    unsigned index = 0;
    sscanf(hardware->index().c_str(), s_indexFormat, &index);
    for (signed char i = 0; i < m_images.count(); i++) {
        if (m_images.at(i).m_isHidden)
            continue;
        CASWDLString name(m_images.at(i).m_name);
        int version = 1;
        if (!s_isSimulated) {
            if (m_images.at(i).m_type == 0)
                version = startupVersion(m_images.at(i).m_address);
            else if (m_images.at(i).m_type == 1 || m_images.at(i).m_type == 2)
                version = fpgaVersion(m_images.at(i).m_address);
            else if (m_images.at(i).m_type == 3 || m_images.at(i).m_type == 6)
                version = readVersion(versionFile(m_images.at(i)));
            else if (m_images.at(i).m_type == 5)
                version = iocVersion(m_images.at(i).m_address);
        }
        names.append(name.text());
        indices.append(index);
        states.add(0);
        versions.append(version);
    }
}
