/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSWDataBufferC1Eii=0x086e4058 _ZN13CSWDataBufferD1Ev=0x086e40b8 _ZN13CSWDeviceListC1Eii=0x0860f394 _ZN13CSWDeviceListD1Ev=0x0860caa4 _ZN9CSWStringD1Ev=0x08609ae0 _ZN16CASWDLModuleInfoC1Ev=0x086df27c _ZN20CASWDLModuleInfoMostC1ER13CSWDataBuffer=0x086daca4 _ZN20CASWDLModuleInfoMostD1Ev=0x086daba4 _ZN23CASWDLDeviceDescriptionC2ERK9CSWStringhiiiih=0x0865b088 _ZN27CASWDLDeviceDescriptionMostC1ERK9CSWStringhiiiih=0x086cb7b0 _ZN27CASWDLDeviceDescriptionMostC1ERKS_=0x086cb954 _ZN27CASWDLDeviceDescriptionMostD1Ev=0x086cb7f0 _ZTV27CASWDLDeviceDescriptionMost=0x095c8a4c _ZN16CASWDLModuleInfoD1Ev=0x086df378 */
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

class CASWDLModuleLog {
public:
    void remove(const CSWString &medium, const CSWString &device, const CSWString &module, unsigned char number,
                int application) __asm__("FUN_08657aa4");
};

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern CASWDLModuleLog *s_moduleLog __asm__("d_09a38464");
extern const CSWString *s_medium __asm__("d_09a3845c");
extern const char s_file[] __asm__("s_095c8a5c");

static inline CASWDLModuleLog *moduleLog()
{
    return s_moduleLog;
}

static inline const CSWString &medium()
{
    return *s_medium;
}

static inline int isSame(const CSWString &left, const CSWString &right)
{
    return right == left;
}

static inline int isDifferent(const CSWString &left, const CSWString &right)
{
    return right != left;
}

static inline int isTrue(int value)
{
    return value;
}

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
                                         const CSWDataList &data, CASWDLDeviceDescriptionMost *other)
{
    CSWDeviceList removed(2, 2);
    int isChanged = count != m_moduleCount;
    int i;
    int j;
    if (other) {
        for (i = 0; i < other->m_moduleCount; i++) {
            CASWDLModuleInfo &module = other->m_modules.at(i);
            for (j = 0; j < m_moduleCount; j++) {
                if (isSame(m_modules.at(j).name(), module.name()))
                    break;
            }
            if (j >= m_moduleCount) {
                CASWDLModuleInfo added;
                addModule(added);
                m_moduleCount++;
            }
        }
        for (i = m_moduleCount - 1; i >= 0; i--) {
            CASWDLModuleInfo &module = m_modules.at(i);
            for (j = 0; j < other->m_moduleCount; j++) {
                if (isTrue(isSame(other->m_modules.at(j).name(), module.name()) || module.name().empty()))
                    break;
            }
            if (j >= other->m_moduleCount) {
                removed.append(module.name());
                removeModule(i);
                if (m_moduleCount)
                    m_moduleCount--;
            }
        }
    } else {
        if (m_moduleCount)
            hbAssertFailed(193, s_file);
        while (count != m_moduleCount) {
            CASWDLModuleInfo added;
            addModule(added);
            m_moduleCount++;
        }
    }
    setBlockSize(blockSize);
    setHardware(hardware);
    setSoftware(software);
    setId(id);
    if (isChanged || (other && hasOtherModules(other)))
        m_data = data;
    if (!other) {
        if (!readModules(data, count, state() == 0 || state() == 4))
            return false;
    } else {
        CASWDLDeviceDescriptionMost previous(*this);
        for (j = 0; j < m_modules.count(); j++) {
            if (isDifferent(other->m_modules.at(j).name(), m_modules.at(j).name())) {
                int k;
                for (k = 0; k < previous.m_moduleCount; k++) {
                    if (previous.m_modules.at(k).name() == other->m_modules.at(j).name()) {
                        const CASWDLModuleInfo &found = previous.m_modules.at(k);
                        m_modules.at(j) = found;
                        break;
                    }
                }
                if (k >= previous.m_moduleCount) {
                    const CASWDLModuleInfo &module = other->m_modules.at(j);
                    m_modules.at(j) = module;
                }
            }
        }
        if (!readModules(data, count, 1))
            return false;
        setSelected(true);
    }
    if (other && moduleLog()) {
        for (int k = removed.count() - 1; k >= 0; k--)
            moduleLog()->remove(medium(), m_name, removed.item(k), number(), 255);
    }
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
