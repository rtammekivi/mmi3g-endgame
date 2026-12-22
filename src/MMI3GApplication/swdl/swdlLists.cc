/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_crcTrace __asm__("d_09cf58c0");
extern const CHBTraceInfo s_adapterTrace __asm__("d_09ce5598");
extern const char s_crcResult[] __asm__("s_095cef38");
extern const char s_bths[] __asm__("s_095cc118");

struct CCrc32 {
    void add(unsigned char value) __asm__("FUN_08c7cdf4");
    int m_0[2];
    unsigned m_crc;
};

void addCrc32(const unsigned char *data, int size, CCrc32 *crc) __asm__("FUN_086eb484");
void addCrc32(const unsigned char *data, int size, CCrc32 *crc)
{
    CHBTrace trace(&s_crcTrace);
    if (!data)
        return;
    while (size--)
        crc->add(*data++);
    if (trace.isEnabled(64))
        trace.debug(s_crcResult, crc->m_crc);
}

struct CByteStream {
    int size() __asm__("FUN_08fd67a4");
    int next(unsigned short index) __asm__("FUN_08fd6780");
};

extern const unsigned short s_crcHigh[] __asm__("d_095d2da8");
extern const unsigned short s_crcLow[] __asm__("d_095d2ba8");

struct CStreamCrc {
    int add(CByteStream *stream) __asm__("FUN_086f8f64");
    int m_0[2];
    unsigned m_crc;
};

int CStreamCrc::add(CByteStream *stream)
{
    if (!stream)
        return 0;
    int count = 0;
    while (count < stream->size()) {
        unsigned char index = stream->next(count) ^ m_crc;
        unsigned high = s_crcHigh[index];
        unsigned low = s_crcLow[index];
        m_crc = ((high << 16) + low) ^ (m_crc >> 8);
        count++;
    }
    return 0;
}

struct CTextList {
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    void removeRange(int from, int to) __asm__("FUN_080b4860");
    int count() const { return m_count; }
    int m_count;
    int m_4[3];
};

struct CSwdlAdapter {
    void componentFinished(const CHBString &name) __asm__("FUN_086d49e4");
    void sendState(int index, int state) __asm__("FUN_086b2a78");
    int m_0[32];
    CTextList m_components;
};

void CSwdlAdapter::componentFinished(const CHBString &name)
{
    CHBTrace trace(&s_adapterTrace);
    for (int i = 0; i < m_components.count(); i++) {
        if (name == m_components[i]) {
            sendState(i, 1);
            return;
        }
    }
}

struct CSwdlDeviceInfo {
    CASWDLString name() const __asm__("FUN_08609eac");
    int m_0[4];
    unsigned char m_type;
};

struct CSwdlDeviceTypes {
    int contains(const CASWDLString &name, unsigned char type) __asm__("FUN_086803c4");
};

int sameText(const CASWDLString &text, const char *other) __asm__("FUN_08609d2c");

struct CSwdlDeviceFilter {
    int accepts(const CSwdlDeviceInfo &info) __asm__("FUN_086d8fa0");
    int m_0[20];
    CSwdlDeviceTypes *m_types;
};

int CSwdlDeviceFilter::accepts(const CSwdlDeviceInfo &info)
{
    unsigned char type = info.m_type;
    if (m_types->contains(info.name(), type))
        return 1;
    return sameText(info.name(), s_bths);
}
