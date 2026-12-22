/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 */
#include "CPersistencePresCtrl.h"

struct SDefaultInt {
    int m_nameSpace;
    int m_key;
    int m_value;
};

struct SDefaultInts {
    SDefaultInt m_values[28];
};

extern const SDefaultInts defaultInts __asm__("d_096ba974");
extern const CHBTraceInfo tiHandleDefaultIntValue __asm__("d_09d03248");
extern const char sFound[] __asm__("s_096ba924");
extern const char sNotFound[] __asm__("s_096baac4");

static inline void warnDefault(CHBTrace &trace, const char *text, const int &nameSpace, const long long &key)
{
    trace.warning(text, nameSpace, key);
}

int CDatabaseAccessPresCtrl::handleDefaultIntValue(const int &nameSpace, const long long &key)
{
    CHBTrace trace(&tiHandleDefaultIntValue);
    if (nameSpace > 4)
        return 0;
    SDefaultInts defaults = defaultInts;
    int count = 28;
    for (signed char i = 0; i < count; i++) {
        if (defaults.m_values[i].m_nameSpace == nameSpace && defaults.m_values[i].m_key == key) {
            writeInt(nameSpace, defaults.m_values[i].m_key, defaults.m_values[i].m_value);
            m_stub->responseReadInt(nameSpace, key, defaults.m_values[i].m_value, 0);
            warnDefault(trace, sFound, nameSpace, key);
            return 1;
        }
    }
    warnDefault(trace, sNotFound, nameSpace, key);
    return 0;
}
