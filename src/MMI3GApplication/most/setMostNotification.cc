/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSetNotification __asm__("d_09d0f890");
extern const char s_0984c4f8[];

class CNotifiedProperty {
public:
    int enable() __asm__("FUN_08c5d65c");
};

class CNotifiedPropertyMap {
public:
    CNotifiedProperty *find(int function) __asm__("FUN_08d89134");
};

const char *mostFunctionName(int function) __asm__("FUN_08d883f8");

struct SMostDevice {
    char m_device[5196];
    CNotifiedPropertyMap *m_properties;
};

class CMostNotifier {
public:
    int setNotification(int function) __asm__("FUN_08da070c");

private:
    SMostDevice *m_device;
};

int CMostNotifier::setNotification(int function)
{
    CHBTrace trace(&traceSetNotification);
    CNotifiedProperty *property = m_device->m_properties->find(function);
    if (property) {
        if (trace.isEnabled(64))
            trace.debug(s_0984c4f8, mostFunctionName(function), function);
        property->enable();
    }
    return 1;
}
