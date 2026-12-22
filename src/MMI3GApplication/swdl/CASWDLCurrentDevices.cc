/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN13CSwdlIdVectorC1Eii=0x0865d7cc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CASWDLCurrentDevices.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceUniqueNames __asm__("d_09ce37bc");
extern const CHBTraceInfo traceHwInstances __asm__("d_09ce37c8");
extern const CHBTraceInfo traceNames __asm__("d_09ce37d4");
extern const CHBTraceInfo traceIds __asm__("d_09ce37e0");
extern const char sText[] __asm__("s_095b326c");
extern const char sComma[] __asm__("s_095b3270");

unsigned CASWDLCurrentDevices::idOfInstance(int instance) const
{
    CSwdlLock lock(m_mutex);
    for (int i = 0; i < m_instances.count(); i++) {
        if (instance == m_instances.at(i).m_value)
            return m_instances.at(i).m_id;
    }
    return 0;
}

CSwdlString CASWDLCurrentDevices::dumpUniqueNames() const
{
    CHBTrace trace(&traceUniqueNames);
    CSwdlLock lock(m_mutex);
    CSwdlString result;
    int count = m_devices.count();
    for (int i = 0; i < count; i++) {
        const CSwdlCurrentDevice &device = m_devices.valueAt(i);
        result << device.m_name << sText << device.m_hwInstance;
        if (i + 1 < count)
            result << sComma;
    }
    return result;
}

CSwdlString CASWDLCurrentDevices::dumpHwInstances() const
{
    CHBTrace trace(&traceHwInstances);
    CSwdlLock lock(m_mutex);
    CSwdlString result;
    int count = m_devices.count();
    for (int i = 0; i < count; i++) {
        result << m_devices.valueAt(i).m_hwInstance;
        if (i + 1 < count)
            result << sComma;
    }
    return result;
}

CSwdlString CASWDLCurrentDevices::dumpNames() const
{
    CHBTrace trace(&traceNames);
    CSwdlLock lock(m_mutex);
    CSwdlString result;
    int count = m_devices.count();
    for (int i = 0; i < count; i++) {
        result << m_devices.valueAt(i).m_name;
        if (i + 1 < count)
            result << sComma;
    }
    return result;
}

int CASWDLCurrentDevices::contains(const CSwdlString &name, int hwInstance) const
{
    CSwdlLock lock(m_mutex);
    for (int i = 0; i < m_devices.count(); i++) {
        const CSwdlCurrentDevice &device = m_devices.valueAt(i);
        if (device.m_name == name && device.m_hwInstance == hwInstance)
            return 1;
    }
    return 0;
}

CSwdlString CASWDLCurrentDevices::dumpIds() const
{
    CHBTrace trace(&traceIds);
    CSwdlLock lock(m_mutex);
    CSwdlString result;
    result.setDecimal(0);
    int count = m_devices.count();
    for (int i = 0; i < count; i++) {
        result << (int) m_devices.at(i).m_id;
        if (i + 1 < count)
            result << sComma;
    }
    return result;
}

int CASWDLCurrentDevices::hasCriticalUnlockDuringFlashTimeout() const
{
    CSwdlLock lock(m_mutex);
    for (int i = 0; i < m_criticalUnlocks.count(); i++) {
        if (m_criticalUnlocks.valueAt(i))
            return 1;
    }
    return 0;
}

CSwdlIdVector CASWDLCurrentDevices::idsWithCriticalUnlock() const
{
    CSwdlLock lock(m_mutex);
    CSwdlIdVector result(1, 1);
    for (int i = 0; i < m_criticalUnlocks.count(); i++) {
        if (m_criticalUnlocks.valueAt(i))
            result.append(m_criticalUnlocks.at(i).m_id);
    }
    return result;
}
