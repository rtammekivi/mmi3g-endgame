/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CSWStringC1Ev=0x08609ac0 _ZN9CSWStringD1Ev=0x08609ae0 _Znwj=0x0807e738 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN9CSWLogPtrI15CASWDLLogModuleIiEEC1EPS1_=0x0868d958 _ZN9CSWLogPtrI15CASWDLLogModuleIsEEC1EPS1_=0x0868f45c _ZNK9CSWLogPtrI15CASWDLLogModuleIiEEptEv=0x0868d898 _ZNK9CSWLogPtrI15CASWDLLogModuleIsEEptEv=0x0868f39c _ZN9CSWLogPtrI15CASWDLLogModuleIiEED1Ev=0x0868db58 _ZN9CSWLogPtrI15CASWDLLogModuleIsEED1Ev=0x0868f65c _ZN15CASWDLLogModuleIiEC1Ev=0x0868dea4 _ZN15CASWDLLogModuleIsEC1Ev=0x0868f9a8 _ZN9CSWLogPtrI22CASWDLLogModuleVersionIiEEC1EPS1_=0x0868d968 _ZN9CSWLogPtrI22CASWDLLogModuleVersionIsEEC1EPS1_=0x0868f46c _ZNK9CSWLogPtrI22CASWDLLogModuleVersionIiEEptEv=0x0868d8c4 _ZNK9CSWLogPtrI22CASWDLLogModuleVersionIsEEptEv=0x0868f3c8 _ZN9CSWLogPtrI22CASWDLLogModuleVersionIiEED1Ev=0x0868d9b0 _ZN9CSWLogPtrI22CASWDLLogModuleVersionIsEED1Ev=0x0868f4b4 _ZN22CASWDLLogModuleVersionIiEC1Ev=0x0868d850 _ZN22CASWDLLogModuleVersionIsEC1Ev=0x0868f34c _ZN10CSWLogListI15CASWDLLogModuleIiEE6appendERK9CSWLogPtrIS1_E=0x0868ed38 _ZN10CSWLogListI15CASWDLLogModuleIsEE6appendERK9CSWLogPtrIS1_E=0x0869084c _ZN10CSWLogListI22CASWDLLogModuleVersionIiEE6appendERK9CSWLogPtrIS1_E=0x0868eec8 _ZN10CSWLogListI22CASWDLLogModuleVersionIsEE6appendERK9CSWLogPtrIS1_E=0x086909dc _ZN10CSWLogListI15CASWDLLogModuleIiEE9removeAllEv=0x0868eba8 _ZN10CSWLogListI15CASWDLLogModuleIsEE9removeAllEv=0x086906bc _ZN10CSWLogListI15CASWDLLogModuleIiEE6shrinkEv=0x0868e0ac _ZN10CSWLogListI15CASWDLLogModuleIsEE6shrinkEv=0x0868fbb0 _ZNK10CSWLogListI15CASWDLLogModuleIiEE5countEv=0x0868da54 _ZNK10CSWLogListI22CASWDLLogModuleVersionIiEE5countEv=0x0868da30 _ZNK10CSWLogListI15CASWDLLogModuleIiEE2atEi=0x0868e0f8 _ZNK10CSWLogListI22CASWDLLogModuleVersionIiEE2atEi=0x0868e448 _ZN25CASWDLLogPreConditionDataIiE4readEv=0x0868eee0 _ZN25CASWDLLogPreConditionDataIsE4readEv=0x086909f4 _ZNK25CASWDLLogPreConditionDataIiE9validSizeEv=0x0868e510 _ZNK25CASWDLLogPreConditionDataIiE11invalidSizeEv=0x0868e6fc _ZNK25CASWDLLogPreConditionDataIiE4sizeEv=0x0868e46c _ZNK25CASWDLLogPreConditionDataIiE10copiedSizeEv=0x0868e658 */
#include "CASWDLLogPreConditionReader.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CSWFile.h"

template <class Size>
CASWDLLogModuleVersion<Size>::CASWDLLogModuleVersion()
    : m_number(0), m_result(3), m_validSize(0), m_invalidSize(0), m_size(0), m_copiedSize(0), m_selected(3),
      m_needed(3)
{
}

template <class Size> int CASWDLLogPreConditionData<Size>::validSize() const
{
    if (m_current < m_modules.count() && m_version < m_modules.at(m_current)->m_versions.count())
        return m_modules.at(m_current)->m_versions.at(m_version)->m_validSize;
    return 0x10000;
}

template <class Size> int CASWDLLogPreConditionData<Size>::invalidSize() const
{
    if (m_current < m_modules.count() && m_version < m_modules.at(m_current)->m_versions.count())
        return m_modules.at(m_current)->m_versions.at(m_version)->m_invalidSize;
    return 0x10000;
}

template <class Size> int CASWDLLogPreConditionData<Size>::size() const
{
    if (m_current < m_modules.count() && m_version < m_modules.at(m_current)->m_versions.count())
        return m_modules.at(m_current)->m_versions.at(m_version)->m_size;
    return 0x10000;
}

template <class Size> int CASWDLLogPreConditionData<Size>::copiedSize() const
{
    if (m_current < m_modules.count() && m_version < m_modules.at(m_current)->m_versions.count())
        return m_modules.at(m_current)->m_versions.at(m_version)->m_copiedSize;
    return 0x10000;
}

template <class Size> void CASWDLLogPreConditionData<Size>::read()
{
    m_modules.removeAll();
    m_modules.shrink();
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWFileReader reader;
    if (reader.open(container->preFile(), 0, true)) {
        unsigned char count = 0;
        unsigned char version = 0;
        if (!reader.read(version) || !reader.read(m_updated) || !reader.read(m_failed) || !reader.read(m_skipped)
            || !reader.read(reinterpret_cast<unsigned char &>(m_state)) || !reader.read(count))
            return;
        for (int i = 0; i < count; i++) {
            CSWLogPtr<CASWDLLogModule<Size> > module(new CASWDLLogModule<Size>);
            unsigned char state = 0;
            CSWString hardwareVersion;
            CSWString softwareVersion;
            if (!reader.read(module->m_name) || !reader.read(module->m_number) || !reader.read(state)
                || !reader.read(hardwareVersion) || !reader.read(softwareVersion)
                || !reader.read(reinterpret_cast<unsigned char &>(module->m_type)))
                return;
            module->m_state = state;
            module->m_hardwareVersion = hardwareVersion;
            module->m_softwareVersion = softwareVersion;
            unsigned char versionCount = 0;
            if (!reader.read(versionCount))
                return;
            for (int j = 0; j < versionCount; j++) {
                CSWLogPtr<CASWDLLogModuleVersion<Size> > entry(new CASWDLLogModuleVersion<Size>);
                unsigned char selected = 0;
                unsigned char needed = 0;
                unsigned char result = 0;
                if (!reader.read(entry->m_name) || !reader.read(entry->m_number) || !reader.read(result)
                    || !reader.read(entry->m_validSize) || !reader.read(entry->m_invalidSize)
                    || !reader.read(entry->m_size) || !reader.read(entry->m_copiedSize) || !reader.read(selected)
                    || !reader.read(needed))
                    return;
                entry->m_selected = selected;
                entry->m_needed = needed;
                entry->m_result = result;
                module->m_versions.append(entry);
            }
            m_modules.append(module);
        }
    }
}

template CASWDLLogModuleVersion<short>::CASWDLLogModuleVersion();
template void CASWDLLogPreConditionData<short>::read();
template void CASWDLLogPreConditionData<int>::read();
template int CASWDLLogPreConditionData<int>::validSize() const;
template int CASWDLLogPreConditionData<int>::invalidSize() const;
template int CASWDLLogPreConditionData<int>::size() const;
template int CASWDLLogPreConditionData<int>::copiedSize() const;
