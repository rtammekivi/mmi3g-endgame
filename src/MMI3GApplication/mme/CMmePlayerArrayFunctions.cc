/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN27CHBLogFuncPropArrayOfRecordC2EP16CHBLogFuncConfig=0x08c60388 _ZN27CHBLogFuncPropArrayOfRecordD2Ev=0x08c603d4 _ZN14CHBLogFuncBase5resetEv=0x08c6d80c _ZN15CHBRecordColumnD1Ev=0x0805f374 _ZN15CHBRecordColumnD2Ev=0x0805f374 _ZN15CHBNumberColumnC1Ev=0x08098974 _ZN15CHBStringColumnC1Ev=0x081b8ff4 _ZN15CHBStreamColumnC1Ev=0x081b9014 _ZN13CHBFlagColumnC1Ev=0x081a9694 _ZN12CHBParaUInt8C1EiRK13CHBUInt8Range=0x0809ca50 _ZN11CHBParaInt8C1EiRK12CHBInt8Range=0x0809c8cc _ZN13CHBParaUInt16C1EiRK14CHBUInt16Range=0x0809cc98 _ZN12CHBParaInt16C1EiRK13CHBInt16Range=0x0809cb14 _ZN13CHBParaUInt32C1EiRK14CHBUInt32Range=0x0809cf20 _ZN18CHBParaShortStreamC1Ej=0x0809b8c0 _ZN11CHBParaFlagC1Ei=0x0809e614 _ZN13CHBParaStringC1ERK9CHBStringjiPFS0_PKciEPFiS2_PcicEc=0x08c57028 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CHBParaBoolFieldC1Ej=0x08c57ec8 _ZN23CHBParaClassifiedStreamC1EtRK9CHBString=0x08c7cfa8 _ZN9CHBStringC1EPKc=0x08078040 _ZN16CHBMessageStreamC1Ev=0x0807dd08 _ZN16CHBMessageStreamD1Ev=0x0807d524 _ZN17CHBParameterArrayC1Ei=0x08099550 _ZTV18CMmePlayerArray107=0x099e158c _ZN18CMmePlayerArray107C1Ev=0x09207648 _ZN19CHBLogFuncPropArrayC2EP16CHBLogFuncConfig=0x08c628a0 _ZTV18CMmePlayerArray117=0x099e151c _ZN18CMmePlayerArray117C1Ev=0x09207888 */
#include "CMmePlayerArrayFunctions.h"
#include "CHBMOSTConfigManager.h"

CMmePlayerArray107::CMmePlayerArray107()
    : CHBLogFuncPropArray(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(0, uint8Range)
    , m_parameter1(0, uint8Range)
    , m_parameter2(0, uint8Range)
    , m_parameter3(0, uint8Range)
    , m_parameter4(0, uint8Range)
    , m_parameter5(0, uint8Range)
    , m_parameter6(0, uint8Range)
    , m_parameter7(0, uint8Range)
    , m_parameter8(0, uint8Range)
    , m_parameter9(0, uint8Range)
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 0x107;
    m_maxSize = 10;
    m_column.append(&m_parameter0);
    m_column.append(&m_parameter1);
    m_column.append(&m_parameter2);
    m_column.append(&m_parameter3);
    m_column.append(&m_parameter4);
    m_column.append(&m_parameter5);
    m_column.append(&m_parameter6);
    m_column.append(&m_parameter7);
    m_column.append(&m_parameter8);
    m_column.append(&m_parameter9);
    m_flags = 0x9002;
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
    m_setMask.resize(m_maxSize, 0);
    m_getMask.resize(m_maxSize, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}

CMmePlayerArray117::CMmePlayerArray117()
    : CHBLogFuncPropArray(CHBMOSTConfigManager::instance()->defaultConfig())
    , m_parameter0(0, uint8Range)
    , m_parameter1(0, uint8Range)
    , m_parameter2(0, uint8Range)
    , m_parameter3(0, uint8Range)
    , m_parameter4(0, uint8Range)
    , m_parameter5(0, uint8Range)
    , m_parameter6(0, uint8Range)
    , m_parameter7(0, uint8Range)
    , m_parameter8(0, uint8Range)
    , m_parameter9(0, uint8Range)
{
    m_16 = 1;
    m_notifiable = 1;
    m_20 = 0;
    m_functionId = 0x117;
    m_maxSize = 10;
    m_column.append(&m_parameter0);
    m_column.append(&m_parameter1);
    m_column.append(&m_parameter2);
    m_column.append(&m_parameter3);
    m_column.append(&m_parameter4);
    m_column.append(&m_parameter5);
    m_column.append(&m_parameter6);
    m_column.append(&m_parameter7);
    m_column.append(&m_parameter8);
    m_column.append(&m_parameter9);
    m_flags = 0x9002;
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
    m_setMask.resize(m_maxSize, 0);
    m_getMask.resize(m_maxSize, 0);
    m_incMask.resize(1, 0);
    m_decMask.resize(1, 0);
}
