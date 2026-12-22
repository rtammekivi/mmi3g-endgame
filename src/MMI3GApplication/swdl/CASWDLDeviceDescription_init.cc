/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlDeviceC1ERK11CSwdlStringS2_S2_ih=0x0865afc0 _ZN11CSwdlDeviceC1ERK11CSwdlStringhiiiih=0x0865b088 _ZN11CSwdlDeviceC1Ev=0x0865b154 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN15CSwdlCodeVectorC1Eii=0x0865ae90 _ZN17CSwdlModuleVectorC1Eii=0x08644dac _ZTV11CSwdlDevice=0x095b2fc4 */
#include "CASWDownloadCtrlDataContainer.h"

extern const char sDefault[] __asm__("s_095b31f0");

CSwdlDevice::CSwdlDevice(const CSwdlString &name, const CSwdlString &serialNumber, const CSwdlString &partNumber, int state,
                         unsigned char type)
    : m_name(name), m_index(0), m_busId(0), m_18(0), m_updateState(0), m_deviceType(241), m_language(-1), m_targetLanguage(-1),
      m_2c(0), m_30(0), m_type(type), m_codes(0, 1), m_modules(5, 10), m_state(state), m_b0(0), m_isExcluded(0),
      m_isLanguageOutdated(0), m_bc(0), m_c0(0), m_c4(0), m_serialNumber(serialNumber), m_partNumber(partNumber)
{
}

CSwdlDevice::CSwdlDevice(const CSwdlString &name, unsigned char index, int busId, int language, int a, int b, unsigned char type)
    : m_name(name), m_index(index), m_busId(busId), m_18(busId), m_updateState(0), m_deviceType(241), m_language(language),
      m_targetLanguage(language), m_2c(a), m_30(b), m_type(type), m_codes(60, 10), m_modules(4, 4), m_state(2), m_b0(0),
      m_isExcluded(0), m_isLanguageOutdated(0), m_bc(0), m_c0(0), m_c4(0), m_serialNumber(sDefault), m_partNumber(sDefault)
{
}

CSwdlDevice::CSwdlDevice()
    : m_index(0), m_busId(0), m_18(0), m_updateState(0), m_deviceType(241), m_language(-1), m_targetLanguage(-1), m_2c(0), m_30(0),
      m_type(0), m_codes(60, 10), m_modules(4, 4), m_state(2), m_b0(0), m_isExcluded(0), m_isLanguageOutdated(0), m_bc(0), m_c0(0),
      m_c4(0), m_serialNumber(sDefault), m_partNumber(sDefault)
{
}
