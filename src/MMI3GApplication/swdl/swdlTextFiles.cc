/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c _ZN11CFormatTextC1Eiic=0x08c56f64 _ZN11CFormatTextD1Ev=0x08c57098 */
#define CASWDLSTRING_FROM_TEXT
#include "CASWDLString.h"
#include "libcImports.h"

struct CSwdlTextFile {
    int write(const CASWDLString &name, const CASWDLString &version) __asm__("FUN_086e4ce4");
    int setName(const CASWDLString &name, int create) __asm__("FUN_086e5588");
    int read(CASWDLString &text) __asm__("FUN_086e44f8");
    int store(const CASWDLString &text) __asm__("FUN_086e4ffc");
    int m_0[25];
};

class CSwdlTarget {
public:
    CHBString persistentName() __asm__("FUN_086d4e2c");
    CHBString versionText() __asm__("FUN_086d5144");
    void writeVersion() __asm__("FUN_086d517c");
    void openVersionFile() __asm__("FUN_086d4e64");
    void startUpdate() __asm__("FUN_086b172c");
    void updateFailed(int reason) __asm__("FUN_086b1870");
    void setProgress(int progress) __asm__("FUN_086b19c4");
    void showMessage(int kind, const CHBString &text) __asm__("FUN_086b1a6c");
    int m_0[86];
    CSwdlTextFile m_file;
    int m_1bc[18];
    int m_written;
};

extern const char s_empty[] __asm__("d_095caeac");

void CSwdlTarget::writeVersion()
{
    m_file.write(CASWDLString(persistentName()), CASWDLString(versionText()));
}

void CSwdlTarget::openVersionFile()
{
    startUpdate();
    CASWDLString name(persistentName().c_str());
    if (!m_file.setName(name, 1)) {
        updateFailed(129);
    } else {
        m_written = 0;
        setProgress(0);
        showMessage(0, CHBString(s_empty));
    }
}

class CFormatText {
public:
    CFormatText(int from, int to, char mark);
    ~CFormatText();
    int read(const void *source, int size) __asm__("FUN_08c57460");
    const CHBString &text() __asm__("FUN_08c57118");
    int m_0[12];
};

int readText(const void *source, int, CASWDLString &result) __asm__("FUN_086e41f8");
CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
int readText(const void *source, int, CASWDLString &result)
{
    CFormatText format(0, 0, 63);
    if (format.read(source, 0)) {
        assignText(result, CASWDLString(format.text()));
        return 1;
    }
    return 0;
}

int findText(const CHBString &text, const CHBString &part, int from) __asm__("FUN_086e37c4");
int positionIn(const CASWDLString &, CHBStringIterator &at, const CHBString &text) __asm__("FUN_086e3444");

int findText(const CHBString &text, const CHBString &part, int from)
{
    CHBString rest = text.mid(text.length() - from);
    CHBStringIterator found = rest.find(part);
    int at = positionIn((const CASWDLString &)text, found, rest);
    if (at == -1)
        return -1;
    from += at;
    return from;
}

int findName(const CASWDLString &text, const CASWDLString &part, int from) __asm__("FUN_086e3724");
int findName(const CASWDLString &text, const CASWDLString &part, int from)
{
    if (from == 0) {
        CHBStringIterator found = text.m_text.find(part.m_text);
        return positionIn(text, found, text.m_text);
    }
    if (from < 0 || (unsigned)from >= (unsigned)text.length())
        return -1;
    CASWDLString rest = text.mid(from);
    int at = findName(rest, part, 0);
    if (at == -1)
        return -1;
    from += at;
    return from;
}
