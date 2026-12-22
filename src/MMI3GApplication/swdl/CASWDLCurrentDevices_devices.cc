/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN13CSwdlIdVectorC1Eii=0x0865d7cc _ZN18CSwdlCurrentDeviceC1ERK11CSwdlStringhi=0x0865baf0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CASWDLCurrentDevices.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceFilePath __asm__("d_09ce3738");
extern const CHBTraceInfo traceAdd __asm__("d_09ce3750");
extern const CHBTraceInfo traceObsolete __asm__("d_09ce375c");
extern const CHBTraceInfo traceRemove __asm__("d_09ce3744");
extern const char sDot[] __asm__("s_095b326c");
extern const char sGetUserInfoFilePath0x[] __asm__("s_095b3394");
extern const char sSlash[] __asm__("s_095b33b8");
extern const char sGetUserInfoFilePath0xNotFound[] __asm__("s_095b33bc");
extern const char sAddToCurrentDevices0x[] __asm__("s_095b33e4");
extern const char sCASWDLCurrentDevicesCpp[] __asm__("s_095b324c");
extern const char sRemoveObsoleteDevices0x0x[] __asm__("s_095b3408");
extern const char sRemoveFromCurrentDevices0x[] __asm__("s_095b343c");
extern const char sNotRemovedFromCurrentDevices0xNot[] __asm__("s_095b3460");

CSwdlString CASWDLCurrentDevices::getUserInfoFilePath(unsigned id) const
{
    CHBTrace trace(&traceFilePath);
    CSwdlLock lock(m_mutex);
    CSwdlString result;
    int i = m_devices.find(id);
    if (i != -1) {
        const CSwdlCurrentDevice &device = m_devices.valueAt(i);
        CSwdlString name(device.m_name);
        if (device.m_hwInstance)
            name << sDot << device.m_hwInstance;
        CSwdlString variant = variantOf(id);
        CSwdlString version = versionOf(id);
        if (trace.isEnabled(64))
            trace.debug(sGetUserInfoFilePath0x, id, name.c_str(), variant.c_str(), version.c_str());
        if (variant.isEmpty())
            result = name;
        else
            result << name << sSlash << variant << sSlash << version;
    } else {
        trace.warning(sGetUserInfoFilePath0xNotFound, id);
    }
    return result;
}

CSwdlString CASWDLCurrentDevices::uniqueName(unsigned id) const
{
    CSwdlLock lock(m_mutex);
    const CSwdlCurrentDevice &device = m_devices.valueAt(m_devices.find(id));
    CSwdlString result(device.m_name);
    result << sDot << device.m_hwInstance;
    return result;
}

unsigned CASWDLCurrentDevices::idOfUniqueName(const CSwdlString &name) const
{
    CSwdlLock lock(m_mutex);
    for (int i = 0; i < count(); i++) {
        unsigned id = idAt(i);
        CSwdlString candidate = uniqueName(id);
        if (candidate == name)
            return id;
    }
    return 0xffff;
}

void CASWDLCurrentDevices::add(unsigned id, const CSwdlString &name, unsigned char hwInstance, int type)
{
    CHBTrace trace(&traceAdd);
    CSwdlLock lock(m_mutex);
    if (trace.isEnabled(64))
        trace.debug(sAddToCurrentDevices0x, name.c_str(), hwInstance, id);
    m_devices.insert(id, CSwdlCurrentDevice(name, hwInstance, type));
    notifyChanged();
}

CSwdlIdVector CASWDLCurrentDevices::removeObsoleteDevices()
{
    CHBTrace trace(&traceObsolete);
    CSwdlIdVector result(1, 1);
    CSwdlLock lock(m_mutex);
    CSwdlDeviceVector &devices = CASWDownloadCtrlDataContainer::instance()->deviceTable();
    int i = m_devices.count();
    while (--i >= 0) {
        const CSwdlCurrentDevice &current = m_devices.valueAt(i);
        unsigned id = m_devices.at(i).m_id;
        CSwdlDevice *device = devices.findByName(current.m_name, current.m_hwInstance);
        if (!device)
            hbAssertFailed(2094, sCASWDLCurrentDevicesCpp);
        if (device->m_isExcluded || device->m_deviceType == 240 || (device->m_busId != id && device->m_busId != 0xffff)) {
            if (trace.isEnabled(64))
                trace.debug(sRemoveObsoleteDevices0x0x, current.m_name.c_str(), current.m_hwInstance, device->isExcluded(), device->updateStatus(),
                            device->busId(), id);
            m_devices.remove(i);
            notifyChanged();
            result.append(device->m_busId);
        }
    }
    return result;
}

void CASWDLCurrentDevices::remove(unsigned id)
{
    CHBTrace trace(&traceRemove);
    CSwdlLock lock(m_mutex);
    int i = m_devices.find(id);
    if (i != -1) {
        trace.info(sRemoveFromCurrentDevices0x, id);
        m_devices.remove(i);
        notifyChanged();
    } else {
        trace.warning(sNotRemovedFromCurrentDevices0xNot, id);
    }
}
