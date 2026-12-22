/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN28CHBFunctionPropUShortTriplesC1Ev=0x08099274 _ZN28CHBFunctionPropUShortTriplesD0Ev=0x08099064 _ZN28CHBFunctionPropUShortTriplesD1Ev=0x08099170 _ZTV28CHBFunctionPropUShortTriples=0x093d82f4 _ZN28CHBFunctionPropArrayOfRecordC2Ev=0x080a8040 _ZN28CHBFunctionPropArrayOfRecordD2Ev=0x080a80cc _ZN19CHBParaNumberVectorC1Ev=0x08098974 _ZN19CHBParaNumberVectorD1Ev=0x0805f374 _ZN13CHBParaNumberC1EtRK17CHBParaNumberInfo=0x0809cc98 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CHBFunctionPropUShortTriples.h"

extern const CHBParaNumberInfo ushortInfo __asm__("d_09a6b9f8");

CHBFunctionPropUShortTriples::CHBFunctionPropUShortTriples()
{
    m_4[0] = 1;
    m_notifiable = 1;
    m_4[1] = 0;
    m_autoStatus = 1;
    m_repliesToSender = 1;
    m_196 = 0;
    m_204 = 0;
    m_functionId = 0x94;
    m_maxSize = 255;
    m_234 = 255;
    m_recordSize = 3;
    for (int i = 0; i < m_maxSize; i++) {
        CHBParaNumber *first = new CHBParaNumber(static_cast<unsigned short>(0), ushortInfo);
        m_first.append(first);
        CHBParaNumber *second = new CHBParaNumber(static_cast<unsigned short>(0), ushortInfo);
        m_second.append(second);
        CHBParaNumber *third = new CHBParaNumber(static_cast<unsigned short>(0), ushortInfo);
        m_third.append(third);
    }
    m_20 = 0x9002;
    for (int i = 0; i < m_maxSize; i++) {
        m_statusParams.append(m_first.at(i));
        m_statusParams.append(m_second.at(i));
        m_statusParams.append(m_third.at(i));
    }
    m_statusMask.resize(m_maxSize * m_recordSize, 0);
}

CHBFunctionPropUShortTriples::~CHBFunctionPropUShortTriples()
{
    int i;
    for (i = m_maxSize - 1; i >= 0; i--) {
        CHBParaNumber *parameter = m_first.at(i);
        m_first.remove(i, i);
        delete parameter;
    }
    for (i = m_maxSize - 1; i >= 0; i--) {
        CHBParaNumber *parameter = m_second.at(i);
        m_second.remove(i, i);
        delete parameter;
    }
    for (i = m_maxSize - 1; i >= 0; i--) {
        CHBParaNumber *parameter = m_third.at(i);
        m_third.remove(i, i);
        delete parameter;
    }
}
