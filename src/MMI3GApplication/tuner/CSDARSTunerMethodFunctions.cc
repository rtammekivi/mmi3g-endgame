/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CHBParaBoolFieldC1Ej=0x08c57ec8 _ZN23CHBParaClassifiedStreamC1EtRK9CHBString=0x08c7cfa8 _ZN9CHBStringC1EPKc=0x08078040 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZTV20CSDARSTunerMethodfa3=0x099e1c3c _ZN20CSDARSTunerMethodfa3C1Ev=0x0920a10c _ZN28CHBLogFuncMethodUnclassifiedC2EP16CHBLogFuncConfig=0x08c64c20 */
#include "CSDARSTunerMethodFunctions.h"
#include "CHBMOSTConfigManager.h"

extern const CHBUInt8Range sdarsMethodRange1 __asm__("d_09d83158");
extern const CHBUInt8Range sdarsMethodRange2 __asm__("d_09d83148");
CHBString decodeTunerText(const char *text, int size) __asm__("FUN_08c7ac40");

static inline void setValue(int &field, const int &value)
{
    field = value;
}

CSDARSTunerMethodfa3::CSDARSTunerMethodfa3()
    : CHBLogFuncMethodUnclassified(CHBMOSTConfigManager::instance()->defaultConfig(0))
    , m_parameter0(0, sdarsMethodRange1)
    , m_parameter1(0, sdarsMethodRange2)
    , m_parameter2(0, uint8Range)
    , m_parameter3(0, uint8Range)
    , m_parameter4(0, uint8Range)
    , m_parameter5(CHBString(), 10, 0, decodeTunerText, 0, '?')
    , m_parameter6(0, uint8Range)
    , m_parameter7(0, uint8Range)
{
    m_16 = 1;
    m_20 = 0;
    setValue(m_acceptSessions, 0);
    m_functionId = 0xfa3;
    setValue(m_checkProcessing, 0);
    m_flags = 0x9804;
    m_resultParams.reserve(6);
    m_resultParams.append(&m_parameter0);
    m_resultParams.append(&m_parameter1);
    m_resultParams.append(&m_parameter2);
    m_resultParams.append(&m_parameter3);
    m_resultParams.append(&m_parameter4);
    m_resultParams.append(&m_parameter5);
    m_startParams.reserve(0);
    m_startResultParams.reserve(1);
    m_startResultParams.append(&m_parameter1);
    m_abortParams.reserve(0);
    m_resultMask.resize(6, 0);
    m_startMask.resize(0, 0);
    m_startMask.resize(1, 0);
    m_abortMask.resize(0, 0);
}
