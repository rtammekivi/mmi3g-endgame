/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo activationTrace __asm__("d_09cfc84c");
extern const char noOwner[] __asm__("s_0965759c");
extern const char msgActivated[] __asm__("s_096575a0");
extern const char msgAlreadyActive[] __asm__("s_096575cc");
extern const char msgOtherActive[] __asm__("s_096575fc");
extern const char msgDeactivated[] __asm__("s_09657650");
extern const char msgNotActive[] __asm__("s_0965767c");

class CBrowserActivation {
public:
    bool activate(int active) __asm__("FUN_0881f358");
    const char *name() const __asm__("FUN_0881f348");

private:
    int m_0;
    CHBString m_name;
    static CHBString s_active __asm__("d_09cfc83c");
};

bool CBrowserActivation::activate(int active)
{
    CHBTrace trace(&activationTrace);
    if (active) {
        if (CHBString(noOwner) == s_active) {
            if (trace.isEnabled(64))
                trace.debug(msgActivated, name());
            s_active = m_name;
            return true;
        }
        if (m_name == s_active) {
            trace.error(msgAlreadyActive, name());
            return true;
        }
        trace.error(msgOtherActive, name(), s_active.c_str());
        return false;
    }
    if (m_name == s_active) {
        if (trace.isEnabled(64))
            trace.debug(msgDeactivated, name());
        s_active = noOwner;
        return true;
    }
    trace.error(msgNotActive, name(), s_active.c_str());
    return false;
}
