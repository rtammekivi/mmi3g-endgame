/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CHBParaBoolFieldC1Ej=0x08c57ec8 _ZN23CHBParaClassifiedStreamC1EtRK9CHBString=0x08c7cfa8 _ZN9CHBStringC1EPKc=0x08078040 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZN20CHBLogFuncPropRecordC2EP16CHBLogFuncConfig=0x08186f54 _ZN26CHBLogFuncPropUnclassifiedC2EP16CHBLogFuncConfig=0x08186ecc _ZTV16CCarBAPRecord433=0x099dd260 _ZN16CCarBAPRecord433C1Ev=0x091e0364 _ZTV16CCarBAPRecord434=0x099dd2d0 _ZN16CCarBAPRecord434C1Ev=0x091e0fe4 _ZTV16CCarBAPRecord435=0x099dd340 _ZN16CCarBAPRecord435C1Ev=0x091e1554 _ZTV16CCarBAPRecord436=0x099dd3b0 _ZN16CCarBAPRecord436C1Ev=0x091e19e8 _ZTV16CCarBAPRecord437=0x099dd420 _ZN16CCarBAPRecord437C1Ev=0x091e1d48 _ZTV16CCarBAPRecord438=0x099dd490 _ZN16CCarBAPRecord438C1Ev=0x091e2148 _ZTV16CCarBAPRecord439=0x099dd500 _ZN16CCarBAPRecord439C1Ev=0x091e24ac _ZTV16CCarBAPRecord43a=0x099dd570 _ZN16CCarBAPRecord43aC1Ev=0x091e2804 _ZTV16CCarBAPRecord440=0x099dd650 _ZN16CCarBAPRecord440C1Ev=0x091e2d20 _ZTV16CCarBAPRecord442=0x099dd6c0 _ZN16CCarBAPRecord442C1Ev=0x091e332c _ZTV16CCarBAPRecord445=0x099dd730 _ZN16CCarBAPRecord445C1Ev=0x091e372c _ZTV16CCarBAPRecord446=0x099dd7a0 _ZN16CCarBAPRecord446C1Ev=0x091e3a18 _ZN16CCarBAPRecord437D1Ev=0x091e1f4c _ZN16CCarBAPRecord437D0Ev=0x091e2000 _ZN16CCarBAPRecord442D1Ev=0x091e3530 _ZN16CCarBAPRecord442D0Ev=0x091e35e4 _ZN20CHBLogFuncPropRecordD2Ev=0x08186f80 _ZN12CHBParaUInt8D1Ev=0x0809cfb4 _ZN18CHBParaShortStreamD1Ev=0x0809b908 */
#include "CCarBAPRecordFunctions.h"
#include "CHBMOSTConfigManager.h"

extern const CHBUInt8Range carBAPRange1 __asm__("d_09d81b08");
extern const CHBUInt8Range carBAPRange2 __asm__("d_09d81af8");
extern const CHBUInt8Range carBAPRange3 __asm__("d_09d81ae8");
extern const CHBUInt8Range carBAPRange4 __asm__("d_09d81ad8");
extern const CHBUInt8Range carBAPRange5 __asm__("d_09d81ac8");
extern const CHBUInt8Range carBAPRange6 __asm__("d_09d81ab8");
extern const CHBUInt8Range carBAPRange7 __asm__("d_09d81aa8");
extern const CHBUInt8Range carBAPRange8 __asm__("d_09d81a98");
extern const CHBUInt8Range carBAPRange9 __asm__("d_09d81a88");
extern const CHBUInt8Range carBAPRange10 __asm__("d_09d81a78");
extern const CHBUInt8Range carBAPRange11 __asm__("d_09d81a68");
extern const CHBUInt8Range carBAPRange12 __asm__("d_09d81a58");
extern const CHBUInt8Range carBAPRange13 __asm__("d_09d81a48");
extern const CHBUInt8Range carBAPRange14 __asm__("d_09d81a38");
extern const CHBUInt8Range carBAPRange15 __asm__("d_09d81a28");
extern const CHBUInt8Range carBAPRange16 __asm__("d_09d81a18");
extern const CHBUInt8Range carBAPRange17 __asm__("d_09d81a08");
extern const CHBUInt8Range carBAPRange18 __asm__("d_09d819f8");
extern const CHBUInt8Range carBAPRange19 __asm__("d_09d819e8");
extern const CHBUInt8Range carBAPRange20 __asm__("d_09d819d8");
extern const CHBUInt8Range carBAPRange21 __asm__("d_09d819c8");
extern const CHBUInt8Range carBAPRange22 __asm__("d_09d819b8");
extern const CHBUInt8Range carBAPRange23 __asm__("d_09d819a8");
extern const CHBUInt8Range carBAPRange24 __asm__("d_09d81998");
extern const CHBUInt8Range carBAPRange25 __asm__("d_09d81988");
extern const CHBUInt8Range carBAPRange26 __asm__("d_09d81978");
extern const CHBUInt8Range carBAPRange27 __asm__("d_09d81968");
extern const CHBUInt8Range carBAPRange28 __asm__("d_09d81958");
extern const CHBUInt8Range carBAPRange29 __asm__("d_09d81948");
extern const CHBUInt8Range carBAPRange30 __asm__("d_09d81938");
extern const CHBUInt8Range carBAPRange31 __asm__("d_09d81928");
extern const CHBUInt8Range carBAPRange32 __asm__("d_09d81918");
extern const CHBUInt8Range carBAPRange33 __asm__("d_09d81908");
extern const CHBUInt8Range carBAPRange34 __asm__("d_09d818f8");
extern const CHBUInt8Range carBAPRange35 __asm__("d_09d818e8");
extern const CHBUInt8Range carBAPRange36 __asm__("d_09d818d8");
extern const CHBUInt8Range carBAPRange37 __asm__("d_09d818c8");
extern const CHBUInt8Range carBAPRange38 __asm__("d_09d818b8");
extern const CHBUInt8Range carBAPRange39 __asm__("d_09d818a8");
extern const CHBUInt8Range carBAPRange40 __asm__("d_09d81898");
extern const CHBUInt8Range carBAPRange41 __asm__("d_09d81888");
extern const CHBUInt8Range carBAPRange42 __asm__("d_09d81878");
extern const CHBUInt8Range carBAPRange43 __asm__("d_09d81868");
extern const CHBUInt8Range carBAPRange44 __asm__("d_09d81858");
extern const CHBUInt8Range carBAPRange45 __asm__("d_09d81848");
extern const CHBUInt8Range carBAPRange46 __asm__("d_09d81838");
extern const CHBUInt8Range carBAPRange47 __asm__("d_09d81828");
extern const CHBUInt8Range carBAPRange48 __asm__("d_09d81818");
extern const CHBUInt8Range carBAPRange49 __asm__("d_09d81808");
extern const CHBUInt8Range carBAPRange50 __asm__("d_09d817f8");
extern const CHBUInt8Range carBAPRange51 __asm__("d_09d817e8");
extern const CHBUInt8Range carBAPRange52 __asm__("d_09d817c8");
extern const CHBUInt8Range carBAPRange53 __asm__("d_09d817b8");
extern const CHBUInt8Range carBAPRange54 __asm__("d_09d817a8");
extern const CHBUInt8Range carBAPRange55 __asm__("d_09d81798");
extern const CHBUInt8Range carBAPRange56 __asm__("d_09d81788");
extern const CHBUInt8Range carBAPRange57 __asm__("d_09d81778");
extern const CHBUInt8Range carBAPRange58 __asm__("d_09d81768");
extern const CHBUInt8Range carBAPRange59 __asm__("d_09d81758");
extern const CHBUInt8Range carBAPRange60 __asm__("d_09d81748");
extern const CHBUInt8Range carBAPRange61 __asm__("d_09d81738");
extern const CHBUInt8Range carBAPRange62 __asm__("d_09d81728");
extern const CHBUInt8Range carBAPRange63 __asm__("d_09d81718");
extern const CHBUInt8Range carBAPRange64 __asm__("d_09d81708");
extern const CHBUInt8Range carBAPRange65 __asm__("d_09d816f8");
extern const CHBUInt8Range carBAPRange66 __asm__("d_09d816e8");
extern const CHBUInt8Range carBAPRange67 __asm__("d_09d816d8");
extern const CHBUInt8Range carBAPRange68 __asm__("d_09d816c8");

CCarBAPRecord433::CCarBAPRecord433()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(8)
    , m_parameter1(0, uint8Range)
    , m_parameter2(0, carBAPRange1)
    , m_parameter3(0, carBAPRange2)
    , m_parameter4(0, carBAPRange3)
    , m_parameter5(0, carBAPRange4)
    , m_parameter6(0, carBAPRange5)
    , m_parameter7(0, carBAPRange6)
    , m_parameter8(0, carBAPRange7)
    , m_parameter9(0, carBAPRange8)
    , m_parameter10(0, carBAPRange9)
    , m_parameter11(0, carBAPRange10)
    , m_parameter12(0, carBAPRange11)
    , m_parameter13(0, carBAPRange12)
    , m_parameter14(0, carBAPRange13)
    , m_parameter15(0, uint8Range)
    , m_parameter16(0, uint8Range)
    , m_parameter17(0, uint8Range)
    , m_parameter18(0, uint8Range)
    , m_parameter19(0, uint8Range)
    , m_parameter20(0, uint8Range)
    , m_parameter21(0, uint8Range)
    , m_parameter22(0, uint8Range)
    , m_parameter23(0, uint8Range)
    , m_parameter24(0, carBAPRange14)
    , m_parameter25(0)
    , m_parameter26(0)
    , m_parameter27(0, carBAPRange15)
    , m_parameter28(0, carBAPRange16)
    , m_parameter29(0, carBAPRange17)
    , m_parameter30(0)
    , m_parameter31(0)
    , m_parameter32(0, carBAPRange18)
    , m_parameter33(0)
    , m_parameter34(0)
    , m_parameter35(0, carBAPRange19)
    , m_parameter36(0)
    , m_parameter37(0)
    , m_parameter38(0, carBAPRange20)
    , m_parameter39(0)
    , m_parameter40(0)
    , m_parameter41(0, carBAPRange21)
    , m_parameter42(0)
    , m_parameter43(0)
    , m_parameter44(0, carBAPRange22)
    , m_parameter45(0)
    , m_parameter46(0)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x433;
    m_paramCount = 47;
    m_flags = 0x9000;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_statusParams.append(&m_parameter3);
    m_statusParams.append(&m_parameter4);
    m_statusParams.append(&m_parameter5);
    m_statusParams.append(&m_parameter6);
    m_statusParams.append(&m_parameter7);
    m_statusParams.append(&m_parameter8);
    m_statusParams.append(&m_parameter9);
    m_statusParams.append(&m_parameter10);
    m_statusParams.append(&m_parameter11);
    m_statusParams.append(&m_parameter12);
    m_statusParams.append(&m_parameter13);
    m_statusParams.append(&m_parameter14);
    m_statusParams.append(&m_parameter15);
    m_statusParams.append(&m_parameter16);
    m_statusParams.append(&m_parameter17);
    m_statusParams.append(&m_parameter18);
    m_statusParams.append(&m_parameter19);
    m_statusParams.append(&m_parameter20);
    m_statusParams.append(&m_parameter21);
    m_statusParams.append(&m_parameter22);
    m_statusParams.append(&m_parameter23);
    m_statusParams.append(&m_parameter24);
    m_statusParams.append(&m_parameter25);
    m_statusParams.append(&m_parameter26);
    m_statusParams.append(&m_parameter27);
    m_statusParams.append(&m_parameter28);
    m_statusParams.append(&m_parameter29);
    m_statusParams.append(&m_parameter30);
    m_statusParams.append(&m_parameter31);
    m_statusParams.append(&m_parameter32);
    m_statusParams.append(&m_parameter33);
    m_statusParams.append(&m_parameter34);
    m_statusParams.append(&m_parameter35);
    m_statusParams.append(&m_parameter36);
    m_statusParams.append(&m_parameter37);
    m_statusParams.append(&m_parameter38);
    m_statusParams.append(&m_parameter39);
    m_statusParams.append(&m_parameter40);
    m_statusParams.append(&m_parameter41);
    m_statusParams.append(&m_parameter42);
    m_statusParams.append(&m_parameter43);
    m_statusParams.append(&m_parameter44);
    m_statusParams.append(&m_parameter45);
    m_statusParams.append(&m_parameter46);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord434::CCarBAPRecord434()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(3)
    , m_parameter1(0, carBAPRange23)
    , m_parameter2(0, carBAPRange24)
    , m_parameter3(0, carBAPRange25)
    , m_parameter4(0, carBAPRange26)
    , m_parameter5(0, carBAPRange27)
    , m_parameter6(0)
    , m_parameter7(0)
    , m_parameter8(0, carBAPRange28)
    , m_parameter9(0, carBAPRange29)
    , m_parameter10(0, carBAPRange30)
    , m_parameter11(0, carBAPRange31)
    , m_parameter12(0, carBAPRange32)
    , m_parameter13(0, carBAPRange33)
    , m_parameter14(0, carBAPRange34)
    , m_parameter15(0, carBAPRange35)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 0;
    m_functionId = 0x434;
    m_paramCount = 16;
    m_flags = 0x8001;
    m_statusParams.reserve(0);
    m_setParams.reserve(2);
    m_setParams.append(&m_parameter0);
    m_setParams.append(&m_parameter1);
    m_setParams.append(&m_parameter2);
    m_setParams.append(&m_parameter3);
    m_setParams.append(&m_parameter4);
    m_setParams.append(&m_parameter5);
    m_setParams.append(&m_parameter6);
    m_setParams.append(&m_parameter7);
    m_setParams.append(&m_parameter8);
    m_setParams.append(&m_parameter9);
    m_setParams.append(&m_parameter10);
    m_setParams.append(&m_parameter11);
    m_setParams.append(&m_parameter12);
    m_setParams.append(&m_parameter13);
    m_setParams.append(&m_parameter14);
    m_setParams.append(&m_parameter15);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord435::CCarBAPRecord435()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(8)
    , m_parameter1(0, uint8Range)
    , m_parameter2(0, carBAPRange36)
    , m_parameter3(0, uint8Range)
    , m_parameter4(0, carBAPRange37)
    , m_parameter5(0, uint8Range)
    , m_parameter6(0, uint8Range)
    , m_parameter7(0, uint8Range)
    , m_parameter8(0, uint8Range)
    , m_parameter9(0, uint8Range)
    , m_parameter10(0, uint8Range)
    , m_parameter11(0, uint8Range)
    , m_parameter12(0, uint8Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x435;
    m_paramCount = 13;
    m_flags = 0x9000;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_statusParams.append(&m_parameter3);
    m_statusParams.append(&m_parameter4);
    m_statusParams.append(&m_parameter5);
    m_statusParams.append(&m_parameter6);
    m_statusParams.append(&m_parameter7);
    m_statusParams.append(&m_parameter8);
    m_statusParams.append(&m_parameter9);
    m_statusParams.append(&m_parameter10);
    m_statusParams.append(&m_parameter11);
    m_statusParams.append(&m_parameter12);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord436::CCarBAPRecord436()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(2)
    , m_parameter1(0, carBAPRange38)
    , m_parameter2(0, carBAPRange39)
    , m_parameter3(0, carBAPRange40)
    , m_parameter4(0, uint8Range)
    , m_parameter5(0, uint8Range)
    , m_parameter6(0, uint8Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 0;
    m_functionId = 0x436;
    m_paramCount = 7;
    m_flags = 0x8001;
    m_statusParams.reserve(0);
    m_setParams.reserve(2);
    m_setParams.append(&m_parameter0);
    m_setParams.append(&m_parameter1);
    m_setParams.append(&m_parameter2);
    m_setParams.append(&m_parameter3);
    m_setParams.append(&m_parameter4);
    m_setParams.append(&m_parameter5);
    m_setParams.append(&m_parameter6);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord437::CCarBAPRecord437()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(4)
    , m_parameter1(0, uint8Range)
    , m_parameter2(0, uint8Range)
    , m_parameter3(0, carBAPRange41)
    , m_parameter4(0, carBAPRange42)
    , m_parameter5(0, uint8Range)
    , m_parameter6(0, carBAPRange43)
    , m_parameter7(0, uint8Range)
    , m_parameter8(0, uint8Range)
    , m_parameter9(0, carBAPRange44)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x437;
    m_paramCount = 10;
    m_flags = 0x9000;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_statusParams.append(&m_parameter3);
    m_statusParams.append(&m_parameter4);
    m_statusParams.append(&m_parameter5);
    m_statusParams.append(&m_parameter6);
    m_statusParams.append(&m_parameter7);
    m_statusParams.append(&m_parameter8);
    m_statusParams.append(&m_parameter9);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord437::~CCarBAPRecord437()
{
    CHBMOSTConfigManager::instance()->release(m_config);
}

CCarBAPRecord438::CCarBAPRecord438()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(3)
    , m_parameter1(0, uint8Range)
    , m_parameter2(0, carBAPRange45)
    , m_parameter3(0, carBAPRange46)
    , m_parameter4(0, carBAPRange47)
    , m_parameter5(0, uint8Range)
    , m_parameter6(0, carBAPRange48)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 0;
    m_functionId = 0x438;
    m_paramCount = 7;
    m_flags = 0x8001;
    m_statusParams.reserve(0);
    m_setParams.reserve(2);
    m_setParams.append(&m_parameter0);
    m_setParams.append(&m_parameter1);
    m_setParams.append(&m_parameter2);
    m_setParams.append(&m_parameter3);
    m_setParams.append(&m_parameter4);
    m_setParams.append(&m_parameter5);
    m_setParams.append(&m_parameter6);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord439::CCarBAPRecord439()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(5)
    , m_parameter1(0, uint8Range)
    , m_parameter2(0, uint8Range)
    , m_parameter3(0, uint8Range)
    , m_parameter4(0, carBAPRange49)
    , m_parameter5(0, uint8Range)
    , m_parameter6(0, uint8Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x439;
    m_paramCount = 7;
    m_flags = 0x9000;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_statusParams.append(&m_parameter3);
    m_statusParams.append(&m_parameter4);
    m_statusParams.append(&m_parameter5);
    m_statusParams.append(&m_parameter6);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord43a::CCarBAPRecord43a()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(3)
    , m_parameter1(0, carBAPRange50)
    , m_parameter2(0, uint8Range)
    , m_parameter3(0, carBAPRange51)
    , m_parameter4(0, uint8Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 0;
    m_functionId = 0x43a;
    m_paramCount = 5;
    m_flags = 0x8001;
    m_statusParams.reserve(0);
    m_setParams.reserve(2);
    m_setParams.append(&m_parameter0);
    m_setParams.append(&m_parameter1);
    m_setParams.append(&m_parameter2);
    m_setParams.append(&m_parameter3);
    m_setParams.append(&m_parameter4);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord440::CCarBAPRecord440()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(6)
    , m_parameter1(0, carBAPRange52)
    , m_parameter2(0, carBAPRange53)
    , m_parameter3(7)
    , m_parameter4(3)
    , m_parameter5(3)
    , m_parameter6(0, carBAPRange54)
    , m_parameter7(0, carBAPRange55)
    , m_parameter8(7)
    , m_parameter9(3)
    , m_parameter10(0, carBAPRange56)
    , m_parameter11(0, carBAPRange57)
    , m_parameter12(0, carBAPRange58)
    , m_parameter13(0, carBAPRange59)
    , m_parameter14(0, carBAPRange60)
    , m_parameter15(0, carBAPRange61)
    , m_parameter16(0, carBAPRange62)
    , m_parameter17(0, carBAPRange63)
    , m_parameter18(0, carBAPRange64)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x440;
    m_paramCount = 19;
    m_flags = 0x9000;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_statusParams.append(&m_parameter3);
    m_statusParams.append(&m_parameter4);
    m_statusParams.append(&m_parameter5);
    m_statusParams.append(&m_parameter6);
    m_statusParams.append(&m_parameter7);
    m_statusParams.append(&m_parameter8);
    m_statusParams.append(&m_parameter9);
    m_statusParams.append(&m_parameter10);
    m_statusParams.append(&m_parameter11);
    m_statusParams.append(&m_parameter12);
    m_statusParams.append(&m_parameter13);
    m_statusParams.append(&m_parameter14);
    m_statusParams.append(&m_parameter15);
    m_statusParams.append(&m_parameter16);
    m_statusParams.append(&m_parameter17);
    m_statusParams.append(&m_parameter18);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord442::CCarBAPRecord442()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(3)
    , m_parameter1(0, carBAPRange65)
    , m_parameter2(0, uint8Range)
    , m_parameter3(0, uint8Range)
    , m_parameter4(0, carBAPRange66)
    , m_parameter5(0, uint8Range)
    , m_parameter6(0, carBAPRange67)
    , m_parameter7(0, uint8Range)
    , m_parameter8(0, carBAPRange68)
    , m_parameter9(0, uint8Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x442;
    m_paramCount = 10;
    m_flags = 0x8001;
    m_statusParams.reserve(0);
    m_setParams.reserve(2);
    m_setParams.append(&m_parameter0);
    m_setParams.append(&m_parameter1);
    m_setParams.append(&m_parameter2);
    m_setParams.append(&m_parameter3);
    m_setParams.append(&m_parameter4);
    m_setParams.append(&m_parameter5);
    m_setParams.append(&m_parameter6);
    m_setParams.append(&m_parameter7);
    m_setParams.append(&m_parameter8);
    m_setParams.append(&m_parameter9);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord442::~CCarBAPRecord442()
{
    CHBMOSTConfigManager::instance()->release(m_config);
}

CCarBAPRecord445::CCarBAPRecord445()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(8)
    , m_parameter1(0, uint8Range)
    , m_parameter2(0, uint8Range)
    , m_parameter3(0, uint8Range)
    , m_parameter4(0, uint8Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x445;
    m_paramCount = 5;
    m_flags = 0x9000;
    m_statusParams.reserve(2);
    m_statusParams.append(&m_parameter0);
    m_statusParams.append(&m_parameter1);
    m_statusParams.append(&m_parameter2);
    m_statusParams.append(&m_parameter3);
    m_statusParams.append(&m_parameter4);
    m_setParams.reserve(0);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}

CCarBAPRecord446::CCarBAPRecord446()
    : CHBLogFuncPropRecord(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(3)
    , m_parameter1(0, uint8Range)
{
    m_16 = 1;
    m_20 = 0;
    m_notifiable = 1;
    m_functionId = 0x446;
    m_paramCount = 2;
    m_flags = 0x8001;
    m_statusParams.reserve(0);
    m_setParams.reserve(2);
    m_setParams.append(&m_parameter0);
    m_setParams.append(&m_parameter1);
    m_setGetParams.reserve(0);
    m_setMask.resize(m_paramCount, 0);
    m_getMask.resize(m_paramCount, 0);
    m_decMask.resize(m_decParams.count(), 0);
    m_incMask.resize(m_incParams.count(), 0);
}
