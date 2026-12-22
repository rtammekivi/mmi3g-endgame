/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 */
#include "CASWDLAutoRun.h"

extern const char sSetMediumFailed[] __asm__("s_095b2934");
extern const char sIncompatibleModules[] __asm__("s_095b2994");
extern const char sVersus[] __asm__("s_095b29b4");
extern const char sSeparator[] __asm__("s_095b29bc");

void CASWDLAutoRun::processSetMediumResult(const int &result, const CHBString &path)
{
    int medium = result;
    if (medium == 1) {
        setMediumAccepted(1);
        m_medium.update(medium);
    } else {
        CHBString message;
        message.format(sSetMediumFailed, medium, path.c_str());
        abort(message);
    }
}

void CASWDLAutoRun::processIncompatibleModules(const CHBList<CHBString> &modules, const CHBList<CHBString> &others)
{
    if (modules.count() == 0) {
        startCompatible();
    } else {
        CHBString message(sIncompatibleModules);
        for (int i = 0; i < modules.count(); i++)
            message.append(modules[i] + sVersus + others[i] + sSeparator);
        abort(message);
    }
}
