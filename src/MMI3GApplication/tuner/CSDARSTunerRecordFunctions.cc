/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CHBParaBoolFieldC1Ej=0x08c57ec8 _ZN23CHBParaClassifiedStreamC1EtRK9CHBString=0x08c7cfa8 _ZN9CHBStringC1EPKc=0x08078040 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN20CHBLogFuncPropRecordC2EP16CHBLogFuncConfig=0x08186f54 _ZN26CHBLogFuncPropUnclassifiedC2EP16CHBLogFuncConfig=0x08186ecc _ZTV20CSDARSTunerRecordf02=0x099e1790 _ZN20CSDARSTunerRecordf02C1Ev=0x09208748 _ZTV20CSDARSTunerRecordf12=0x099e1874 _ZN20CSDARSTunerRecordf12C1Ev=0x092089bc _ZTV20CSDARSTunerRecordf15=0x099e18e4 _ZN20CSDARSTunerRecordf15C1Ev=0x09208d2c _ZTV20CSDARSTunerRecordf51=0x099e1a58 _ZN20CSDARSTunerRecordf51C1Ev=0x0920961c */
#include "CSDARSTunerRecordFunctions.h"
#include "CHBMOSTConfigManager.h"

extern const CHBUInt8Range sdarsRecordRange1 __asm__("d_09d83248");
extern const CHBUInt8Range sdarsRecordRange2 __asm__("d_09d83238");
extern const CHBUInt8Range sdarsRecordRange3 __asm__("d_09d83228");
extern const CHBUInt8Range sdarsRecordRange4 __asm__("d_09d83208");
extern const CHBUInt8Range sdarsRecordRange5 __asm__("d_09d831d8");
extern const CHBUInt8Range sdarsRecordRange6 __asm__("d_09d831c8");
extern const CHBUInt8Range sdarsRecordRange7 __asm__("d_09d831b8");
extern const CHBUInt8Range sdarsRecordRange8 __asm__("d_09d831a8");
extern const CHBUInt8Range sdarsRecordRange9 __asm__("d_09d83198");
extern const CHBUInt8Range sdarsRecordRange10 __asm__("d_09d83188");
extern const CHBUInt8Range sdarsRecordRange11 __asm__("d_09d83178");
CHBString decodeTunerText(const char *text, int size) __asm__("FUN_08c7ac40");

CSDARSTunerRecordf02::CSDARSTunerRecordf02()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(0, sdarsRecordRange1)
    , m_parameter1(0, sdarsRecordRange2)
    , m_parameter2(0, sdarsRecordRange3)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0xf02;
    m_paramCount = 3;
    m_flags = 0x1000;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CSDARSTunerRecordf12::CSDARSTunerRecordf12()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(0, uint8Range)
    , m_parameter1(0, uint8Range)
    , m_parameter2(CHBString(), 8, 0, decodeTunerText, 0, '?')
    , m_parameter3(CHBString(), 36, 0, decodeTunerText, 0, '?')
    , m_parameter4(0, sdarsRecordRange4)
    , m_parameter5(0, uint8Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0xf12;
    m_paramCount = 6;
    m_flags = 0x1000;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_statusParams.append(&m_parameter3);
    m_statusParams.append(&m_parameter4);
    m_statusParams.append(&m_parameter5);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CSDARSTunerRecordf15::CSDARSTunerRecordf15()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(0, uint8Range)
    , m_parameter1(CHBString(), 16, 0, decodeTunerText, 0, '?')
    , m_parameter2(CHBString(), 80, 0, decodeTunerText, 0, '?')
    , m_parameter3(CHBString(), 8, 0, decodeTunerText, 0, '?')
    , m_parameter4(CHBString(), 16, 0, decodeTunerText, 0, '?')
    , m_parameter5(CHBString(), 80, 0, decodeTunerText, 0, '?')
    , m_parameter6(CHBString(), 8, 0, decodeTunerText, 0, '?')
    , m_parameter7(CHBString(), 36, 0, decodeTunerText, 0, '?')
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0xf15;
    m_paramCount = 8;
    m_flags = 0x1000;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_statusParams.append(&m_parameter3);
    m_statusParams.append(&m_parameter4);
    m_statusParams.append(&m_parameter5);
    m_statusParams.append(&m_parameter6);
    m_statusParams.append(&m_parameter7);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CSDARSTunerRecordf51::CSDARSTunerRecordf51()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(0, sdarsRecordRange5)
    , m_parameter1(0, sdarsRecordRange6)
    , m_parameter2(0, sdarsRecordRange7)
    , m_parameter3(0, sdarsRecordRange8)
    , m_parameter4(0, sdarsRecordRange9)
    , m_parameter5(0, sdarsRecordRange10)
    , m_parameter6(0, sdarsRecordRange11)
    , m_parameter7(0, uint8Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0xf51;
    m_paramCount = 8;
    m_flags = 0x1000;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_statusParams.append(&m_parameter3);
    m_statusParams.append(&m_parameter4);
    m_statusParams.append(&m_parameter5);
    m_statusParams.append(&m_parameter6);
    m_statusParams.append(&m_parameter7);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}
