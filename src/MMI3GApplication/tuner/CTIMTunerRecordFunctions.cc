/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CHBParaBoolFieldC1Ej=0x08c57ec8 _ZN23CHBParaClassifiedStreamC1EtRK9CHBString=0x08c7cfa8 _ZN9CHBStringC1EPKc=0x08078040 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN20CHBLogFuncPropRecordC2EP16CHBLogFuncConfig=0x08186f54 _ZN26CHBLogFuncPropUnclassifiedC2EP16CHBLogFuncConfig=0x08186ecc _ZTV18CTIMTunerRecord200=0x099e1d10 _ZN18CTIMTunerRecord200C1Ev=0x0920be50 _ZTV18CTIMTunerRecord203=0x099e1e88 _ZN18CTIMTunerRecord203C1Ev=0x0920c398 _ZTV18CTIMTunerRecord401=0x099e1f6c _ZN18CTIMTunerRecord401C1Ev=0x0920c708 _ZTV18CTIMTunerRecord404=0x099e20c0 _ZN18CTIMTunerRecord404C1Ev=0x0920cad8 */
#include "CTIMTunerRecordFunctions.h"
#include "CHBMOSTConfigManager.h"

extern const CHBUInt8Range timRecordRange1 __asm__("d_09d83378");
extern const CHBUInt8Range timRecordRange2 __asm__("d_09d832f8");
extern const CHBUInt8Range timRecordRange3 __asm__("d_09d832e8");
extern const CHBUInt8Range timRecordRange4 __asm__("d_09d832d8");
extern const CHBUInt8Range timRecordRange5 __asm__("d_09d832c8");
extern const CHBUInt8Range timRecordRange6 __asm__("d_09d83288");
extern const CHBUInt8Range timRecordRange7 __asm__("d_09d83278");

CTIMTunerRecord200::CTIMTunerRecord200()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(0, timRecordRange1)
    , m_parameter1(0, uint16Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x200;
    m_paramCount = 2;
    m_flags = 0x9002;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CTIMTunerRecord203::CTIMTunerRecord203()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(0, timRecordRange2)
    , m_parameter1(0, timRecordRange2)
    , m_parameter2(0, timRecordRange3)
    , m_parameter3(1, timRecordRange4)
    , m_parameter4(1, timRecordRange5)
    , m_parameter5(0, uint16Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 0;
    m_functionId = 0x203;
    m_paramCount = 6;
    m_flags = 0x9007;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_statusParams.append(&m_parameter3);
    m_statusParams.append(&m_parameter4);
    m_statusParams.append(&m_parameter5);
    m_setParams.reserve(2);
    m_setParams.append(&m_parameter0);
    m_setParams.append(&m_parameter1);
    m_setParams.append(&m_parameter2);
    m_setParams.append(&m_parameter3);
    m_setParams.append(&m_parameter4);
    m_setParams.append(&m_parameter5);
    m_setGetParams.reserve(2);
    m_setGetParams.append(&m_parameter0);
    m_setGetParams.append(&m_parameter1);
    m_setGetParams.append(&m_parameter2);
    m_setGetParams.append(&m_parameter3);
    m_setGetParams.append(&m_parameter4);
    m_setGetParams.append(&m_parameter5);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CTIMTunerRecord401::CTIMTunerRecord401()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(0, timRecordRange6)
    , m_parameter1(0, timRecordRange7)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x401;
    m_paramCount = 2;
    m_flags = 0x9002;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CTIMTunerRecord404::CTIMTunerRecord404()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(0, uint8Range)
    , m_parameter1(0)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x404;
    m_paramCount = 2;
    m_flags = 0x9002;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}
