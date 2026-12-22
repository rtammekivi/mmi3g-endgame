/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringD1Ev=0x08609ae0 _ZN10CSWKeyListC1Eii=0x0860f3d4 _ZN10CSWKeyListD1Ev=0x0860c7a4 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN9CHBStringC1EPKc=0x08078040 */
/* asmtree-syms: */
#include "CASWDLDigitalRight.h"
#include "CHBTrace.h"
#include "CSWFile.h"
#include "CSWString.h"

class CSWPublicKey {
public:
    int count() const { return m_count; }
    unsigned char &at(int index) __asm__("FUN_08085ef4");
    bool read(CHBString &error) __asm__("FUN_0869ef60");

private:
    int m_count;
};

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

extern CSWPublicKey s_publicKey __asm__("d_09ce4984");
extern CHBString s_error __asm__("d_09ce4994");
extern const CHBTraceInfo s_traceReadKey __asm__("d_09ce4998");
extern const CHBTraceInfo s_traceNameId __asm__("d_09ce49a4");
extern const CHBTraceInfo s_traceId __asm__("d_09ce49bc");
extern const CHBTraceInfo s_traceCheck __asm__("d_09ce49d4");
extern const char s_empty[] __asm__("d_095bf7c0");
extern const char s_logDirectory[] __asm__("s_095bf7c4");
extern const char s_slash[] __asm__("s_095bf7f4");
extern const char s_nameFormat[] __asm__("s_095bf820");
extern const char s_checkContent[] __asm__("s_095bf828");
extern const char s_name[] __asm__("s_095bf844");
extern const char s_checkFailed[] __asm__("s_095bf84c");

unsigned CASWDLDigitalRight::id() const
{
    CHBTrace trace(&s_traceId);
    return m_content.m_id;
}

int CASWDLDigitalRight::nextLogNumber()
{
    CSWFileReader reader;
    CSWString path;
    for (int i = 1; i <= 11; i++) {
        path = CSWString(s_empty);
        ((path += CSWString(s_logDirectory)) += CSWString(s_slash)) << i;
        if (!reader.directoryExists(path, 0))
            return i;
    }
    return 1;
}

unsigned CASWDLDigitalRight::nameId() const
{
    CHBTrace trace(&s_traceNameId);
    CHBStringIterator slash = m_path.findLast(CHBString(s_slash));
    CHBString name = m_path.mid(slash);
    unsigned id = 0;
    scanText(name.c_str(), s_nameFormat, &id);
    return id;
}

bool CASWDLDigitalRight::checkContent()
{
    bool valid = false;
    CHBTrace trace(&s_traceCheck);
    unsigned expected = nameId();
    if (m_valid && m_content.m_0 == 0x80 && m_content.m_type == 0x80 && id() == expected)
        valid = true;
    trace.info(s_checkContent, s_name, valid);
    if (!valid && m_valid)
        s_error.format(s_checkFailed, m_content.m_type, id(), expected);
    return valid;
}

bool CASWDLDigitalRight::readKey(unsigned char *key, CHBString &error)
{
    CHBTrace trace(&s_traceReadKey);
    if (s_publicKey.count() != 128 && !s_publicKey.read(error))
        return false;
    for (unsigned i = 0; i < 128; i++)
        key[i] = s_publicKey.at(127 - i);
    return true;
}
