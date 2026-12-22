/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlDeviceStatusD1Ev=0x08657e1c _ZN17CSwdlStringVectorD1Ev=0x0860caa4 _ZN7CHBListI17CSwdlDeviceStatusE6appendERKS0_=0x08659188 _ZN7CHBListI17CSwdlDeviceStatusEC1Ev=0x08657eac _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CASWDownloadCtrlDataContainer.h"


int CSwdlDeviceVector::isIncomplete(int i, int isSelectedOnly, int isTarget) const
{
    CSwdlLock lock(m_mutex);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    int phase = container->phase();
    if (container->updatePhase(i) != phase)
        return 0;
    if (isSelectedOnly && device(i).m_deviceType != 1 && device(i).m_deviceType != 2)
        return 0;
    if (device(i).m_updateState != 0 && device(i).m_updateState != 80)
        return 0;
    if (device(i).m_isExcluded)
        return 0;
    int count = device(i).modules().count();
    for (int j = 0; j < count; j++) {
        if ((isTarget && !device(i).modules()[j].m_isBootloaderCurrent) || (!isTarget && (!device(i).modules()[j].m_isApplicationCurrent || !device(i).modules()[j].m_isBootloaderCurrent)))
            return 1;
    }
    if (device(i).m_isLanguageOutdated)
        return 1;
    return 0;
}

CSwdlDevice *CSwdlDeviceVector::findByBusId(int busId, const CSwdlString &name)
{
    CSwdlLock lock(m_mutex);
    int count = this->count();
    for (int i = 0; i < count; i++) {
        CSwdlDevice &candidate = device(i);
        if (candidate.m_busId == busId && (name.isEmpty() || name == candidate.name()))
            return &candidate;
    }
    return 0;
}

CSwdlDevice *CSwdlDeviceVector::findByName(const CSwdlString &name, int index)
{
    CSwdlLock lock(m_mutex);
    int count = this->count();
    for (int i = 0; i < count; i++) {
        CSwdlDevice &candidate = device(i);
        if ((candidate.index() == index || index == -1) && candidate.name() == name)
            return &candidate;
    }
    return 0;
}

void CSwdlDeviceVector::appendVersion(CSwdlStringVector &lines, const CSwdlString &line, const CSwdlDevice &device) const
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlStringVector failed = container->failedDevices();
    int hasFailed = failed.count() > 0;
    bool isFailed = failed.indexOf(device.name()) != -1;
    if ((container->phase() == 4 && hasFailed && isFailed) || (container->phase() == 4 && !hasFailed) || container->phase() != 4)
        lines.append(line);
}

CHBList<CSwdlDeviceStatus> CSwdlDeviceVector::status() const
{
    CSwdlLock lock(m_mutex);
    CHBList<CSwdlDeviceStatus> result;
    for (int i = 0; i < count(); i++)
        result.append(at(i).status());
    return result;
}
