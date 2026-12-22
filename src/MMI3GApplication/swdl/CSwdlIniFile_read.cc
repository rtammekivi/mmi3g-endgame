/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CSwdlVersionC1Ei=0x086eb0e4 _ZN12CSwdlVersionD1Ev=0x086eb108 _ZN14CSwdlTokenizerC1Eii=0x0860f394 _ZN14CSwdlTokenizerD1Ev=0x0860caa4 */
#include "CASWDLString.h"

extern const char s_link[] __asm__("s_095cddc4");
extern const char s_noText[] __asm__("d_095cdd80");

CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
int isEqual(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609cf4");
int compare(const CASWDLString &text, const CASWDLString &pattern, int isExact) __asm__("FUN_086e36d8");

class CSwdlVersion {
public:
    CSwdlVersion(int version);
    ~CSwdlVersion();
    int m_0[2];
};

class CSwdlTokenizer {
public:
    CSwdlTokenizer(int, int);
    ~CSwdlTokenizer();
    void split(const CASWDLString &text) __asm__("FUN_08616010");
    int m_0[7];
};

struct CSwdlIniValue {
    CASWDLString m_name;
    CASWDLString m_value;
};

struct CSwdlIniEntry {
    CSwdlIniValue &value() __asm__("FUN_086df6c8");
};

struct CSwdlIniEntries {
    int count() __asm__("FUN_086df704");
    CSwdlIniEntry &at(int index) __asm__("FUN_086e0138");
};

struct CSwdlIniSectionData {
    int m_0[6];
    CSwdlIniEntries m_entries;
};

struct CSwdlIniSection {
    CSwdlIniSectionData &data() __asm__("FUN_086df69c");
};

struct CSwdlIniSections {
    int count() __asm__("FUN_086df6f4");
    CSwdlIniSection &at(int index) __asm__("FUN_086dfdb8");
    int m_0[5];
};

struct CSwdlIniFile {
    CASWDLString read(int section, const CASWDLString &name) __asm__("FUN_086e12cc");
    CASWDLString readLink(const CASWDLString &link, const CASWDLString &name, CSwdlTokenizer &tokens) __asm__("FUN_086e1008");
    int m_0;
    CSwdlIniSections m_sections;
    int m_version;
};

CASWDLString CSwdlIniFile::read(int section, const CASWDLString &name)
{
    CSwdlVersion version(m_version);
    CASWDLString link;
    if (section >= 0 && section < m_sections.count()) {
        CSwdlIniSection &entry = m_sections.at(section);
        int count = entry.data().m_entries.count();
        for (int i = 0; i < count; i++) {
            CSwdlIniEntry &value = entry.data().m_entries.at(i);
            if (!compare(value.value().m_name, name, 1))
                return CASWDLString(value.value().m_value.c_str());
            if (link.isEmpty() && isEqual(CASWDLString(s_link), value.value().m_name))
                assignText(link, value.value().m_value);
        }
    }
    if (!link.isEmpty()) {
        CSwdlTokenizer tokens(1, 1);
        tokens.split(link);
        return readLink(link, name, tokens);
    }
    return CASWDLString(s_noText);
}
