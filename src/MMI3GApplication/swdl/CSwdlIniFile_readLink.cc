/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN18CSwdlLayoutVersionC1Ei=0x086eb0e4 _ZN18CSwdlLayoutVersionD1Ev=0x086eb108 _ZN14CSwdlTokenizerC1Eii=0x0860f394 _ZN14CSwdlTokenizerD1Ev=0x0860caa4 */
#include "CASWDLString.h"

extern const char s_noText[] __asm__("d_095cdd80");
extern const char s_link[] __asm__("s_095cddc4");

CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
int isEqual(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609cf4");
CASWDLString lowerCase(const CASWDLString &text) __asm__("FUN_086e34c8");

class CSwdlLayoutVersion {
public:
    CSwdlLayoutVersion(int version);
    ~CSwdlLayoutVersion();
    int m_0[2];
};

class CSwdlTokenizer {
public:
    CSwdlTokenizer(int, int);
    ~CSwdlTokenizer();
    int count() __asm__("FUN_0860cfc8");
    const CASWDLString &at(int index) __asm__("FUN_0860fb94");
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
    CASWDLString m_name;
    int m_c[3];
    CSwdlIniEntries m_entries;
};

struct CSwdlIniSection {
    CSwdlIniSectionData &data() __asm__("FUN_086df69c");
};

struct CSwdlIniSections {
    int count() __asm__("FUN_086df6f4");
    CSwdlIniSection &at(int index) __asm__("FUN_086dfa90");
    int m_0[5];
};

struct CSwdlIniFile {
    CASWDLString readLink(const CASWDLString &link, const CASWDLString &name, CSwdlTokenizer &tokens) __asm__("FUN_086e1008");
    int m_0;
    CSwdlIniSections m_sections;
    int m_version;
};

CASWDLString CSwdlIniFile::readLink(const CASWDLString &link, const CASWDLString &name, CSwdlTokenizer &tokens)
{
    CSwdlLayoutVersion version(m_version);
    CASWDLString section(link);
    assignText(section, lowerCase(section));
    CASWDLString key(name);
    assignText(key, lowerCase(key));
    CASWDLString next;
    int count = m_sections.count();
    for (int i = 0; i < count; i++) {
        CSwdlIniSection &entry = m_sections.at(i);
        if (isEqual(entry.data().m_name, section)) {
            int values = entry.data().m_entries.count();
            if (values) {
                for (int j = 0; j < values; j++) {
                    CSwdlIniEntry &value = entry.data().m_entries.at(j);
                    if (isEqual(value.value().m_name, key))
                        return CASWDLString(value.value().m_value.c_str());
                    if (next.isEmpty() && isEqual(CASWDLString(s_link), value.value().m_name))
                        assignText(next, value.value().m_value);
                }
            }
        }
    }
    if (!next.isEmpty()) {
        for (int i = 0; i < tokens.count(); i++) {
            if (isEqual(tokens.at(i), next))
                return CASWDLString(s_noText);
        }
        tokens.split(next);
        return readLink(next, name, tokens);
    }
    return CASWDLString(s_noText);
}
