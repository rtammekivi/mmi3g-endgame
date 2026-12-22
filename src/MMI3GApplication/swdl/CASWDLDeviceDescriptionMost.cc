/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSWDataBufferC1Eii=0x086e4058 _ZN13CSWDataBufferD1Ev=0x086e40b8 _ZN13CSWDeviceListC1Eii=0x0860f394 _ZN13CSWDeviceListD1Ev=0x0860caa4 _ZN9CSWStringD1Ev=0x08609ae0 _ZN16CASWDLModuleInfoC1Ev=0x086df27c _ZN20CASWDLModuleInfoMostC1ER13CSWDataBuffer=0x086daca4 _ZN20CASWDLModuleInfoMostD1Ev=0x086daba4 _ZN23CASWDLDeviceDescriptionC2ERK9CSWStringhiiiih=0x0865b088 _ZN27CASWDLDeviceDescriptionMostC1ERK9CSWStringhiiiih=0x086cb7b0 _ZN27CASWDLDeviceDescriptionMostC1ERKS_=0x086cb954 _ZN27CASWDLDeviceDescriptionMostD1Ev=0x086cb7f0 _ZTV27CASWDLDeviceDescriptionMost=0x095c8a4c _ZN16CASWDLModuleInfoD1Ev=0x086df378 */
/* asmtree-syms: */
#include "CASWDLDeviceDescriptionMost.h"

class CSWDataBuffer {
public:
    CSWDataBuffer(int size, int capacity);
    ~CSWDataBuffer();
    bool assign(const CSWDataList &data) __asm__("FUN_086e438c");
    void rewind() __asm__("FUN_086e413a");
    bool read(unsigned char &value) __asm__("FUN_086e414c");

private:
    int m_0[6];
};

CASWDLDeviceDescriptionMost::CASWDLDeviceDescriptionMost(const CSWString &name, unsigned char number, int id,
                                                         int blockSize, int hardware, int software,
                                                         unsigned char count)
    : CASWDLDeviceDescription(name, number, id, blockSize, hardware, software, count)
{
}

bool CASWDLDeviceDescriptionMost::hasOtherModules(CASWDLDeviceDescriptionMost *other)
{
    for (int i = 0; i < m_modules.count(); i++) {
        if (m_modules.at(i).name() != other->m_modules.at(i).name())
            return true;
    }
    return false;
}

bool CASWDLDeviceDescriptionMost::readModules(const CSWDataList &data, int count, int isSelectable)
{
    CSWDataBuffer buffer(0, data.count());
    if (!buffer.assign(data))
        return false;
    buffer.rewind();
    for (int i = 0; i < count; i++) {
        CASWDLModuleInfo &module = m_modules.at(i);
        if (!module.readInstalled(buffer))
            return false;
        if (!module.m_isChecked)
            checkModule(module, isSelectable, module.m_installedVersion, module.m_availableVersion);
    }
    return true;
}

bool CASWDLDeviceDescriptionMost::setModules(const CSWDataList &data)
{
    m_modules.removeAll();
    CSWDataBuffer buffer(0, data.count());
    if (!buffer.assign(data))
        return false;
    buffer.rewind();
    for (unsigned char i = 0; i < m_moduleCount; i++) {
        CASWDLModuleInfoMost module(buffer);
        if (!module.m_isValid)
            return false;
        m_modules.append(module);
    }
    unsigned char extra = 0;
    if (buffer.read(extra)) {
        m_modules.removeAll();
        return false;
    }
    m_data = data;
    return true;
}

bool CASWDLDeviceDescriptionMost::update(int id, int blockSize, int hardware, int software, int count,
                                         const CSWDataList &data)
{
    setUpdated(0);
    CASWDLDeviceDescriptionMost other(name(), number(), this->id(), this->blockSize(), this->hardware(), this->software(), 0);
    other.m_state = m_state;
    if (!other.update(id, blockSize, hardware, software, count, data, 0))
        return false;
    other.setSelected(true);
    return update(id, blockSize, hardware, software, count, data, &other);
}
